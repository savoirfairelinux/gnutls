#ifndef SMP_LEANCRYPTO_H
#define SMP_LEANCRYPTO_H

/* Leancrypto does not install its umbrella header on Windows. */
#pragma push_macro("getpid")
#pragma push_macro("localtime_r")
#pragma push_macro("read")
#pragma push_macro("write")
#pragma push_macro("close")
#pragma push_macro("open")
#pragma push_macro("fopen")
#undef getpid
#undef localtime_r
#undef read
#undef write
#undef close
#undef open
#undef fopen

#include <leancrypto/lc_dilithium.h>
#include <leancrypto/lc_init.h>
#include <leancrypto/lc_kyber.h>
#include <leancrypto/lc_rng.h>

#pragma pop_macro("fopen")
#pragma pop_macro("open")
#pragma pop_macro("close")
#pragma pop_macro("write")
#pragma pop_macro("read")
#pragma pop_macro("localtime_r")
#pragma pop_macro("getpid")

#endif
