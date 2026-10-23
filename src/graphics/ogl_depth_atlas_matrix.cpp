#include "ogl_depth_atlas.h"

namespace nr::graphics {
// rend_ogl.dll 10058070, 143 bytes. Only exact input/output identity uses temporary storage.
__declspec(noinline) void __cdecl multiply_ogl_atlas_matrix_10058070(void* output, const void* left, const void* right) {
    std::uint32_t scratch[9];
    auto* destination = output == left || output == right ? scratch : output;
    // Preserve the native x87 operand order and each single-precision output store.
    __asm {
        mov eax, left
        mov ecx, right
        mov edx, destination
        add eax, 0Ch
        add edx, 8
        mov ebx, 3
    matrix_column:
        fld dword ptr [ecx + 0Ch]
        fmul dword ptr [eax]
        fld dword ptr [eax - 0Ch]
        fmul dword ptr [ecx]
        add eax, 4
        add edx, 0Ch
        dec ebx
        faddp st(1), st(0)
        fld dword ptr [eax + 8]
        fmul dword ptr [ecx + 18h]
        faddp st(1), st(0)
        fstp dword ptr [edx - 14h]
        fld dword ptr [eax - 10h]
        fmul dword ptr [ecx + 4]
        fld dword ptr [eax + 8]
        fmul dword ptr [ecx + 1Ch]
        faddp st(1), st(0)
        fld dword ptr [eax - 4]
        fmul dword ptr [ecx + 10h]
        faddp st(1), st(0)
        fstp dword ptr [edx - 10h]
        fld dword ptr [eax - 10h]
        fmul dword ptr [ecx + 8]
        fld dword ptr [eax + 8]
        fmul dword ptr [ecx + 20h]
        faddp st(1), st(0)
        fld dword ptr [eax - 4]
        fmul dword ptr [ecx + 14h]
        faddp st(1), st(0)
        fstp dword ptr [edx - 0Ch]
        jne matrix_column
    }
    if (destination != output) {
        auto* words = static_cast<volatile std::uint32_t*>(output);
        for (std::size_t i = 0; i != 9; ++i) words[i] = scratch[i];
    }
}
// rend_ogl.dll 1004B530, 47 bytes. Each sign change uses the original x87 operation.
std::uint32_t __fastcall read_ogl_atlas_origin_1004b530(void* manager, void*, void* output) {
    auto* frame = ogl_frame_field<void*>(manager, 0x1804);
    __asm {
        mov eax, frame
        mov ecx, output
        fld dword ptr [eax + 24h]
        fchs
        fstp dword ptr [ecx]
        fld dword ptr [eax + 28h]
        fchs
        fstp dword ptr [ecx + 4]
        fld dword ptr [eax + 2Ch]
        fchs
        fstp dword ptr [ecx + 8]
    }
    return transform_ogl_transposed_vector_100581a0(output, frame, output);
}
// rend_ogl.dll 1004B580, 67 bytes. The three differences round once to float before transformation.
std::uint32_t __fastcall transform_ogl_atlas_point_1004b580(void* manager, void*, void* output, const void* input) {
    auto* matrix = static_cast<std::uint8_t*>(ogl_frame_field<void*>(manager, 0x1804)) + 0x30;
    std::uint32_t difference[3];
    __asm {
        mov ecx, input
        mov eax, matrix
        lea edx, difference
        fld dword ptr [ecx]
        fsub dword ptr [eax + 24h]
        fstp dword ptr [edx]
        fld dword ptr [ecx + 4]
        fsub dword ptr [eax + 28h]
        fstp dword ptr [edx + 4]
        fld dword ptr [ecx + 8]
        fsub dword ptr [eax + 2Ch]
        fstp dword ptr [edx + 8]
    }
    return transform_ogl_transposed_vector_100581a0(output, matrix, difference);
}
// rend_ogl.dll 1004B5D0, 31 bytes.
void __fastcall transform_ogl_atlas_matrix_1004b5d0(void* manager, void*, void* output, const void* input) {
    auto* matrix = static_cast<std::uint8_t*>(ogl_frame_field<void*>(manager, 0x1804)) + 0x30;
    multiply_ogl_atlas_matrix_10058070(output, matrix, input);
}
// BEGIN BASIS MATH DRAFT
// rend_ogl.dll 1004CC50, 214 bytes. Preserve each x87 load and rounded store.
__declspec(noinline) void __cdecl build_ogl_atlas_basis_1004cc50(void* object, const void* direction) {
    std::uint32_t scratch[6];
    __asm {
        mov edx, direction
        mov ecx, object
        fld	dword ptr [edx + 08h]
        mov	eax, dword ptr [edx]
        fst	dword ptr [ecx + 04ch]
        fld	dword ptr [edx + 04h]
        fld	dword ptr [edx]
        fld	st(1)
        fmulp	st(2), st
        mov	dword ptr [ecx + 034h], eax
        mov	eax, dword ptr [edx + 04h]
        mov	dword ptr [ecx + 040h], eax
        fld	st(0)
        fmul	st, st(1)
        faddp	st(2), st
        fxch	st(1)
        fsqrt
        fcom	qword ptr ogl_depth_atlas_view_10066058
        fstp	st(1)
        fnstsw	ax
        test	ah, 05h
        jp basis_1004cca1
        xor	eax, eax
        mov	dword ptr [ecx + 044h], 03f800000h
        fstp	st(0)
        mov	dword ptr [ecx + 038h], eax
        mov	dword ptr [ecx + 050h], eax
        jmp basis_1004ccbd
basis_1004cca1:
        fdivr	dword ptr ogl_upload_one_100653d0
        mov	dword ptr [ecx + 050h], 00h
        fld	st(0)
        fmul	dword ptr [edx + 04h]
        fchs
        fstp	dword ptr [ecx + 038h]
        fmul	dword ptr [edx]
        fstp	dword ptr [ecx + 044h]
basis_1004ccbd:
        mov	eax, dword ptr [ecx + 040h]
        mov	edx, dword ptr [ecx + 034h]
        fstp	dword ptr scratch[8]
        mov	dword ptr scratch[4], eax
        mov	eax, dword ptr [ecx + 044h]
        mov	dword ptr scratch[16], eax
        mov	dword ptr scratch[0], edx
        fld	dword ptr scratch[16]
        mov	edx, dword ptr [ecx + 038h]
        fmul	dword ptr scratch[0]
        mov	dword ptr scratch[12], edx
        fld	dword ptr scratch[12]
        fmul	dword ptr scratch[4]
        fsubp	st(1), st
        fld	dword ptr scratch[4]
        fmul	dword ptr ogl_image_zero_10065820
        fld	dword ptr scratch[16]
        fmul	dword ptr scratch[8]
        fsubp	st(1), st
        fld	dword ptr scratch[12]
        fmul	dword ptr scratch[8]
        fld	dword ptr scratch[0]
        fmul	dword ptr ogl_image_zero_10065820
        fsubp	st(1), st
        fxch	st(1)
        fstp	dword ptr [ecx + 03ch]
        fstp	dword ptr [ecx + 048h]
        fstp	dword ptr [ecx + 054h]
    }
}
}
