#include ".unsorted/800E96C4.hpp"

#include ".unsorted/800598F8.hpp"
#include ".unsorted/800E4234.hpp"
#include "gs/render/GStexture.hpp"

#include "common.hpp"

Unk8047D604::Unk8047D604() {}

Unk8047D604::~Unk8047D604() {
    for (s32 i = 0; i < 4; i++) {
        _18[i]->fn_8023E2D0();
        _18[i] = NULL;
    }
}

extern "C" {

void fn_800ED1FC(void) {
    fn_8005A44C();
}
}
