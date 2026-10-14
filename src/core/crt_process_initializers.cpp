#include "crt_process_startup.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_run_initializers_006c7a92() {
    __asm {
            MOV EAX,[crt_optional_initializer_0075cb98]
            TEST EAX,EAX
            JZ loc_006c7a9d
            CALL EAX
        loc_006c7a9d:
            PUSH offset crt_c_initializers_0071e7b4 + 0x18
            PUSH offset crt_c_initializers_0071e7b4
            CALL crt_run_table_006c7bb6
            PUSH offset crt_cpp_initializers_0071b000 + 0x37b0
            PUSH offset crt_cpp_initializers_0071b000
            CALL crt_run_table_006c7bb6
            ADD ESP,0x10
            RET
    }
}

}
