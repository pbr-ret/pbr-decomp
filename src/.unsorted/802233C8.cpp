#include ".unsorted/802233C8.hpp"

#include "common.hpp"

/* 0x804932B0 */ GSmtx lbl_804932B0(true);
/* 0x804932E0 */ GSmtx lbl_804932E0(GSvec(0.f, 0.f, 0.f));

// TODO Makes a rotation matrix from three angles. The order (0 to 5) is the order of the axes.
GSmtx *fn_802233C8(GSmtx *mtx, const GSvec *angles, s32 order) {
    switch (order) {
        case 0:
            mtx->setRotRad('X', angles->x);
            mtx->rotate('Y', angles->y);
            mtx->rotate('Z', angles->z);
            break;
        case 1:
            mtx->setRotRad('X', angles->y); // BUG: the axis should be 'Y'
            mtx->rotate('Z', angles->z);
            mtx->rotate('X', angles->x);
            break;
        case 2:
            mtx->setRotRad('Z', angles->z);
            mtx->rotate('X', angles->x);
            mtx->rotate('Y', angles->y);
            break;
        case 3:
            mtx->setRotRad('X', angles->x);
            mtx->rotate('Z', angles->z);
            mtx->rotate('Y', angles->y);
            break;
        case 4:
            mtx->setRotRad('Y', angles->y);
            mtx->rotate('X', angles->x);
            mtx->rotate('Z', angles->z);
            break;
        case 5:
            mtx->setRotRad('Z', angles->z);
            mtx->rotate('Y', angles->y);
            mtx->rotate('X', angles->x);
            break;
        default:
            GSquat rotation;
            GSmath::eulerToQuat(&rotation, const_cast<GSvec *>(angles));
            mtx->setQuat(rotation);
            break;
    }
    return mtx;
}
