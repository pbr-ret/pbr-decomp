#include ".unsorted/8020CA38.hpp"

#include "common.hpp"

// TODO Concatenates two transforms: local applied first, then parent.
void fn_8020D130(Unk8020D130 *dst, Unk8020D130 *parent, Unk8020D130 *local) {
    dst->mTranslation = GSvec(local->mTranslation.x * parent->mScale.x,
                              local->mTranslation.y * parent->mScale.y,
                              local->mTranslation.z * parent->mScale.z);
    GSmath::rotateVec3ByQuat(&dst->mTranslation, &parent->mRotation);
    dst->mTranslation += parent->mTranslation;
    dst->mRotation = parent->mRotation * local->mRotation;
    dst->mScale = GSvec(local->mScale.x * parent->mScale.x,
                        local->mScale.y * parent->mScale.y,
                        local->mScale.z * parent->mScale.z);
}
