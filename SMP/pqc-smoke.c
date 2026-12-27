#include <gnutls/abstract.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void fail(const char *message)
{
	fprintf(stderr, "%s\n", message);
	exit(EXIT_FAILURE);
}

static void check(int ret, const char *operation)
{
	if (ret < 0) {
		fprintf(stderr, "%s: %s\n", operation, gnutls_strerror(ret));
		exit(EXIT_FAILURE);
	}
}

#include "../tests/eagain-common.h"

const char *side;

static unsigned char test_key[32] = {
	1, 2, 3, 4, 5, 6, 7, 8,
};

static int server_key(gnutls_session_t session, const char *username,
		      gnutls_datum_t *key)
{
	(void)session;
	if (strcmp(username, "pqc-test") != 0)
		return -1;
	key->data = gnutls_malloc(sizeof(test_key));
	if (!key->data)
		return GNUTLS_E_MEMORY_ERROR;
	memcpy(key->data, test_key, sizeof(test_key));
	key->size = sizeof(test_key);
	return 0;
}

static void test_tls(const char *priority, gnutls_group_t group)
{
	gnutls_session_t client, server;
	gnutls_psk_client_credentials_t client_cred;
	gnutls_psk_server_credentials_t server_cred;
	const gnutls_datum_t key = { test_key, sizeof(test_key) };
	int cret, sret;

	reset_buffers();
	check(gnutls_psk_allocate_client_credentials(&client_cred),
	      "allocate client PSK credentials");
	check(gnutls_psk_allocate_server_credentials(&server_cred),
	      "allocate server PSK credentials");
	check(gnutls_psk_set_client_credentials(client_cred, "pqc-test", &key,
					       GNUTLS_PSK_KEY_RAW),
	      "set client PSK");
	gnutls_psk_set_server_credentials_function(server_cred, server_key);
	check(gnutls_init(&client, GNUTLS_CLIENT | GNUTLS_NONBLOCK), "init client");
	check(gnutls_init(&server, GNUTLS_SERVER | GNUTLS_NONBLOCK), "init server");
	check(gnutls_credentials_set(client, GNUTLS_CRD_PSK, client_cred),
	      "set client credentials");
	check(gnutls_credentials_set(server, GNUTLS_CRD_PSK, server_cred),
	      "set server credentials");
	check(gnutls_priority_set_direct(client, priority, NULL), "client priority");
	check(gnutls_priority_set_direct(server, priority, NULL), "server priority");
	gnutls_transport_set_ptr(client, client);
	gnutls_transport_set_ptr(server, server);
	gnutls_transport_set_pull_function(client, client_pull);
	gnutls_transport_set_pull_function(server, server_pull);
	gnutls_transport_set_push_function(client, client_push);
	gnutls_transport_set_push_function(server, server_push);
	HANDSHAKE(client, server);
	if (gnutls_protocol_get_version(client) != GNUTLS_TLS1_3 ||
	    gnutls_group_get(client) != group || gnutls_group_get(server) != group)
		fail("TLS 1.3 did not negotiate the required hybrid group");
	printf("Negotiated %s\n", gnutls_group_get_name(group));
	gnutls_deinit(server);
	gnutls_deinit(client);
	gnutls_psk_free_server_credentials(server_cred);
	gnutls_psk_free_client_credentials(client_cred);
}

static void test_mldsa(gnutls_pk_algorithm_t pk, gnutls_sign_algorithm_t sign)
{
	gnutls_privkey_t private_key;
	gnutls_pubkey_t public_key;
	gnutls_datum_t raw, signature;
	unsigned char text[] = "Windows PQC smoke test";
	const gnutls_datum_t message = { text, sizeof(text) - 1 };

	check(gnutls_privkey_init(&private_key), "init ML-DSA private key");
	check(gnutls_pubkey_init(&public_key), "init ML-DSA public key");
	check(gnutls_privkey_generate(private_key, pk, 0, 0), "generate ML-DSA key");
	check(gnutls_pubkey_import_privkey(public_key, private_key, 0, 0),
	      "load ML-DSA public key");
	check(gnutls_pubkey_export_mldsa_raw(public_key, &raw),
	      "export raw ML-DSA public key");
	gnutls_pubkey_deinit(public_key);
	check(gnutls_pubkey_init(&public_key), "init imported ML-DSA public key");
	check(gnutls_pubkey_import_mldsa_raw(public_key, pk, &raw),
	      "import raw ML-DSA public key");
	check(gnutls_privkey_sign_data2(private_key, sign, 0, &message, &signature),
	      "sign with ML-DSA");
	check(gnutls_pubkey_verify_data2(public_key, sign, 0, &message, &signature),
	      "verify with imported ML-DSA public key");
	printf("Verified %s with imported raw public key\n", gnutls_sign_get_name(sign));
	gnutls_free(signature.data);
	gnutls_free(raw.data);
	gnutls_pubkey_deinit(public_key);
	gnutls_privkey_deinit(private_key);
}

int main(void)
{
	check(gnutls_global_init(), "initialize GnuTLS");
	if (!gnutls_check_version(GNUTLS_VERSION) ||
	    strcmp(gnutls_check_version(NULL), GNUTLS_VERSION) != 0)
		fail("GnuTLS header and DLL versions differ");
	test_tls("NORMAL:-VERS-ALL:+VERS-TLS1.3:-KX-ALL:+DHE-PSK:-GROUP-ALL:+GROUP-X25519-MLKEM768",
		 GNUTLS_GROUP_EXP_X25519_MLKEM768);
	test_tls("NORMAL:-VERS-ALL:+VERS-TLS1.3:-KX-ALL:+DHE-PSK:-GROUP-ALL:+GROUP-SECP384R1-MLKEM1024",
		 GNUTLS_GROUP_EXP_SECP384R1_MLKEM1024);
	test_mldsa(GNUTLS_PK_MLDSA44, GNUTLS_SIGN_MLDSA44);
	test_mldsa(GNUTLS_PK_MLDSA65, GNUTLS_SIGN_MLDSA65);
	test_mldsa(GNUTLS_PK_MLDSA87, GNUTLS_SIGN_MLDSA87);
	gnutls_global_deinit();
	return EXIT_SUCCESS;
}
