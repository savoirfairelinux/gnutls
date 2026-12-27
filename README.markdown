GnuTLS for Windows (MSVC)
=========================
[![CI](https://github.com/savoirfairelinux/gnutls/actions/workflows/ci.yml/badge.svg)](https://github.com/savoirfairelinux/gnutls/actions/workflows/ci.yml)
[![GitHub release](https://img.shields.io/github/release/savoirfairelinux/gnutls.svg)](https://github.com/savoirfairelinux/gnutls/releases/latest)
[![GitHub issues](https://img.shields.io/github/issues/savoirfairelinux/gnutls.svg)](https://github.com/savoirfairelinux/gnutls/issues)
[![license](https://img.shields.io/github/license/savoirfairelinux/gnutls.svg)](https://github.com/savoirfairelinux/gnutls)

> **Note**: This project is maintained by [Savoir-faire Linux](https://www.savoirfairelinux.com/), taking over maintenance from ShiftMediaProject. It provides native Windows MSVC build support and serves as the source repository for the `gnutls` port for Windows (x64 and x86) in vcpkg.

## Overview

This project provides native Microsoft Visual Studio (MSVC) build projects and fixes for **GnuTLS** and its dependencies on Windows.

## GnuTLS

GnuTLS is a secure communications library implementing the SSL, TLS and DTLS protocols and technologies around them. [https://www.gnutls.org/](https://www.gnutls.org/)

## Downloads & Packages

- Development libraries and release archives are published on the GitHub [releases](https://github.com/savoirfairelinux/gnutls/releases) page.
- Available for integration via **vcpkg** for Windows (`windows-x64`, `windows-x86`).

## Building with Visual Studio

Visual Studio solution and project files are located in the `SMP/` directory:
- `SMP/libgnutls.sln`
- Run `SMP/project_get_dependencies.bat` to retrieve dependencies (nettle, gmp, zlib).
- Refer to `SMP/readme.txt` for additional configuration options.

### Post-quantum cryptography

The x64 `ReleaseDLLStaticDeps` build can use Leancrypto for hybrid ML-KEM TLS
groups and ML-DSA signatures. It uses the Visual Studio ClangCL toolset
because Leancrypto's headers use Clang extensions. From the repository root,
with vcpkg and the Visual Studio C++ Clang tools installed:

```bat
vcpkg install leancrypto:x64-windows-static-md --overlay-ports=SMP\vcpkg-ports --x-install-root=vcpkg-installed
msbuild SMP\libgnutls.sln /p:Configuration=ReleaseDLLStaticDeps /p:Platform=x64 /p:LeancryptoRoot="%CD%\vcpkg-installed\x64-windows-static-md"
```

Windows CI builds and runs the PQC smoke test against this DLL. Builds without
`LeancryptoRoot` do not enable PQC.

## Issues & Contributing

- For maintainers looking to bump to a newer GnuTLS release, see [MAINTAINERS.md](MAINTAINERS.md).
- For issues and pull requests related to MSVC build support, please use the [issue tracker](https://github.com/savoirfairelinux/gnutls/issues).
- Issues and fixes that apply to upstream GnuTLS should be reported upstream to [GnuTLS GitLab](https://gitlab.com/gnutls/gnutls).

## License

Code authored for MSVC compatibility is licensed under [LGPLv2.1](https://www.gnu.org/licenses/lgpl-2.1.html). All upstream code remains under its original GNU LGPL / GPL license terms.