vcpkg_check_linkage(ONLY_STATIC_LIBRARY)

vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO smuellerDD/leancrypto
    REF "v${VERSION}"
    SHA512 e73684f9597ce4c31d383b7a47c45d2841c881460ad6241e5217f9e2785f66dc211cffe21759a6a0a2145d600e3c434613ee230482f87f091a9ab5549acaf2e2
    HEAD_REF master
)

# Leancrypto uses Clang extensions while targeting the MSVC ABI.
find_program(CLANG_CL NAMES clang-cl
    HINTS "$ENV{VSINSTALLDIR}/VC/Tools/Llvm/x64/bin" "$ENV{ProgramFiles}/LLVM/bin"
    REQUIRED)
set(VCPKG_MESON_NATIVE_FILE "${CURRENT_BUILDTREES_DIR}/clang-cl.ini")
file(WRITE "${VCPKG_MESON_NATIVE_FILE}" "[binaries]\nc = ['${CLANG_CL}']\n")

vcpkg_configure_meson(
    SOURCE_PATH "${SOURCE_PATH}"
    LANGUAGES C
    OPTIONS
        -Dapps=disabled
        -Dtests=disabled
        -Dhqc_128=disabled
        -Dhqc_192=disabled
        -Dhqc_256=disabled
        # GnuTLS provides AES and already links the unprefixed AES-NI symbols.
        -Daes_block=disabled
        -Daes_cbc=disabled
        -Daes_ctr=disabled
        -Daes_kw=disabled
        -Daes_gcm=disabled
        -Daes_xts=disabled
        -Ddrbg_ctr=disabled
)
vcpkg_install_meson()
vcpkg_fixup_pkgconfig()
file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/debug/share")
vcpkg_install_copyright(FILE_LIST "${SOURCE_PATH}/LICENSE" "${SOURCE_PATH}/LICENSE.bsd" "${SOURCE_PATH}/LICENSE.gplv2")
