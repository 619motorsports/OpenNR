// Private address providers. No public callback signature is inferred here.
// Every emitted build must contain exactly RET for each entry.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr::physics {

// RTS 100051D0: C3. The exported userMsgFuncp DATA cell holds this address.
__declspec(noinline) void __cdecl rts_return_only_100051d0(...) {}

// RTS 10016C16: C3. Both original FP callback cells hold this same address.
__declspec(noinline) void __cdecl rts_return_only_10016c16(...) {}

}

#pragma optimize("", on)
#pragma runtime_checks("", restore)
