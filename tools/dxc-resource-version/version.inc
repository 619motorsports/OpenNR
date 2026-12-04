// Resource-only version metadata shared by dxcompiler.dll and dxil.dll.
// The upstream RC template supplies empty names and zero fixed product version.
#undef RC_VERSION_FIELD_1
#undef RC_VERSION_FIELD_2
#undef RC_VERSION_FIELD_3
#undef RC_VERSION_FIELD_4
#define RC_VERSION_FIELD_1 1
#define RC_VERSION_FIELD_2 9
#define RC_VERSION_FIELD_3 2602
#define RC_VERSION_FIELD_4 17

#undef RC_COMPANY_NAME
#undef RC_FILE_DESCRIPTION
#undef RC_FILE_VERSION
#undef RC_PRODUCT_NAME
#undef RC_PRODUCT_VERSION
#define RC_COMPANY_NAME "Microsoft(r) Corporation"
#define RC_FILE_DESCRIPTION "DirectX Compiler - Out Of Band"
#define RC_FILE_VERSION "1.9.2602.17"
#define RC_PRODUCT_NAME "Microsoft(r) DirectX for Windows(r) - Out Of Band"
#define RC_PRODUCT_VERSION "1.9.2602.17 (21d28f727)"
#define RC_COPYRIGHT "(c) Microsoft Corporation. All rights reserved."
