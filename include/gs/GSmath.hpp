#pragma once

#include <cmath>
#include <revolution.h>

#define EPSILON 0.00001f

#define FLOAT_EQUAL(x, y) ((x) - (y) < EPSILON && (x) - (y) > -EPSILON)

// TODO(samm) Unify these ensure_nonzero funcs?

static inline f32 ensure_nonzero(f32 x) {
    if (x < EPSILON && x > -EPSILON) {
        x = (x < 0.f) ? -EPSILON : EPSILON;
    }
    return x;
}

static inline void ensure_nonzero_inplace(f32 *ptr) {
    f32 x = *ptr;
    if (x < EPSILON && x > -EPSILON) {
        *ptr = (x < 0.f) ? -EPSILON : EPSILON;
    }
}

#define SAFE_SQRT(x) (((x) <= 0.f) ? 0.f : sqrtf((x)))

static inline f32 safe_sqrt(f32 x) {
    return (x <= 0.f) ? 0.f : sqrtf(x);
}

#define SAFE_POW(x, y) ((x) > EPSILON ? powf((x), (y)) : ((x) < -EPSILON ? -powf(-(x), (y)) : 0.f))

static inline f32 abs(f32 x) {
    return (x > 0.f) ? x : -x;
}

// The SDK only provides OSSetGQR6 and OSSetGQR7; this is the same for GQR3.
static inline void setGQR3(register u32 type, register u32 scale) {
    register u32 val = ((scale << 8 | type) << 16) | ((scale << 8) | type);

    // clang-format off
    asm { mtspr 0x393, val }
    // clang-format on
}

static inline f32 u8tof32(u8 arg) {
    f32 ret;
    OSu8tof32(&arg, &ret);
    return ret;
}

static inline u8 f32tou8(f32 arg) {
    u8 ret;
    OSf32tou8(&arg, &ret);
    return ret;
}

static inline f32 u16tof32(u16 arg) {
    f32 ret;
    OSu16tof32(&arg, &ret);
    return ret;
}

static inline u16 f32tou16(f32 arg) {
    u16 ret;
    OSf32tou16(&arg, &ret);
    return ret;
}

static inline f32 s16tof32(s16 arg) {
    f32 ret;
    OSs16tof32(&arg, &ret);
    return ret;
}

static inline s16 f32tos16(f32 arg) {
    s16 ret;
    OSf32tos16(&arg, &ret);
    return ret;
}

#define PI 3.14159265f
#define DEG_TO_RAD (PI / 180.f)

struct GSvec2 : Vec2 {
    GSvec2() {}

    GSvec2(f32 x, f32 y) {
        this->x = x;
        this->y = y;
    }

    GSvec2 &operator+=(const GSvec2 &other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    GSvec2 &operator-=(const GSvec2 &other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    GSvec2 &operator*=(f32 scale) {
        x *= scale;
        y *= scale;
        return *this;
    }

    GSvec2 operator*(f32 scale) const {
        return GSvec2(x * scale, y * scale);
    }
};

struct GSvec : public Vec {
    GSvec() {}

    GSvec(f32 x, f32 y, f32 z) {
        this->x = x;
        this->y = y;
        this->z = z;
    }

    GSvec(const GSvec &other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }

    // Pokemon XD's map has __as__5GSvecFRC5GSvec.
    GSvec &operator=(const GSvec &other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    // TODO For unsorted game code still typed Vec (800400E8); remove once that
    // is known to be GSvec.
    GSvec &operator=(const Vec &vec) {
        x = vec.x;
        y = vec.y;
        z = vec.z;
        return *this;
    }

    GSvec &operator-=(const GSvec &other) {
        VECSubtract(this, &other, this);
        return *this;
    }

    GSvec &operator+=(const GSvec &other) {
        VECAdd(this, &other, this);
        return *this;
    }

    GSvec &operator*=(f32 scale) {
        VECScale(this, this, scale);
        return *this;
    }

    void set(f32 x, f32 y, f32 z) {
        this->x = x;
        this->y = y;
        this->z = z;
    }
    void normalize() {
        VECNormalize(this, this);
    }

    // Normalizes unless the vector is about zero.
    void safeNormalize() {
        f32 sqMag = VECSquareMag(this);
        if (sqMag > EPSILON) {
            f32 mag = safe_sqrt(sqMag);
            VECScale(this, this, 1.f / ensure_nonzero(mag));
        }
    }

    bool isZero() const {
        if (!FLOAT_EQUAL(x, 0.f) || !FLOAT_EQUAL(y, 0.f) || !FLOAT_EQUAL(z, 0.f)) {
            return false;
        }
        return true;
    }

    bool isEqual(const GSvec &other) const {
        if (!FLOAT_EQUAL(x, other.x) || !FLOAT_EQUAL(y, other.y) || !FLOAT_EQUAL(z, other.z)) {
            return false;
        }
        return true;
    }

    GSvec operator-() const {
        return GSvec(-x, -y, -z);
    }

    GSvec operator+(const GSvec &other) const {
        GSvec result;
        VECAdd(this, &other, &result);
        return result;
    }

    void subtract(const GSvec &other, GSvec &dst) const {
        VECSubtract(this, &other, &dst);
    }

    GSvec operator-(const GSvec &other) const {
        GSvec result;
        VECSubtract(this, &other, &result);
        return result;
    }

    GSvec operator*(f32 scale) const {
        GSvec result;
        VECScale(this, &result, scale);
        return result;
    }

    f32 dot(const GSvec &other) const {
        return VECDotProduct(this, &other);
    }

    GSvec halfAngle(const GSvec &other) const {
        GSvec result;
        VECHalfAngle(this, &other, &result);
        return result;
    }

    GSvec cross(const GSvec *other) const {
        GSvec result;
        VECCrossProduct(this, other, &result);
        return result;
    }
};

// The name follows GSvec; PBR has no RTTI for it. That a class exists is
// shown by GSnull's constructors, which build their rotation members with
// (0, 0, 0, 1) in the initializer list. The C struct Quaternion has no
// constructors.
struct GSquat : public Quaternion {
    GSquat() {}

    GSquat(f32 x, f32 y, f32 z, f32 w) {
        this->x = x;
        this->y = y;
        this->z = z;
        this->w = w;
    }

    // Not required by any matched function; kept memberwise like GSvec's.
    // Retail never copies a quaternion with lwz/stw, which an implicit copy
    // constructor would do.
    GSquat(const GSquat &other) {
        x = other.x;
        y = other.y;
        z = other.z;
        w = other.w;
    }

    // Proven by fn_8020D130: QUATMultiply into a named local gives the same
    // code in a frame 16 bytes too small; a by-value inline matches.
    GSquat operator*(const GSquat &other) const {
        GSquat result;
        QUATMultiply(this, &other, &result);
        return result;
    }

    GSquat &operator*=(const GSquat &other) {
        QUATMultiply(this, &other, this);
        return *this;
    }

    void invert() {
        QUATInverse(this, this);
    }

    GSquat slerp(const GSquat &other, f32 t) const {
        GSquat result;
        QUATSlerp(this, &other, &result, t);
        return result;
    }

    GSquat squad(const GSquat &a, const GSquat &b, const GSquat &q, f32 t) const {
        GSquat result;
        QUATSquad(this, &a, &b, &q, &result, t);
        return result;
    }

    void setRotAxisRad(const GSvec &axis, f32 rad) {
        QUATRotAxisRad(this, &axis, rad);
    }

    void set(f32 x, f32 y, f32 z, f32 w) {
        this->x = x;
        this->y = y;
        this->z = z;
        this->w = w;
    }
};

// TODO Name unknown. new GSmtx[n] passes GSmtx's empty constructor to
// __construct_new_array, as retail does, only if GSmtx has a base class.
struct _UnkMatrixBase {
    Mtx mMatrix;
};

// Name from XD's map (P5GSmtx in many mangled names, GSmath/GSmtx.o).
struct GSmtx : public _UnkMatrixBase {
    GSmtx() {}

    GSmtx(const GSmtx &other) {
        MTXCopy(other, mMatrix);
    }

    explicit GSmtx(bool identity) {
        if (identity) {
            setIdentity();
        }
    }

    explicit GSmtx(const GSvec &scale) {
        setScale(scale);
    }

    GSmtx(GSvec scale, GSvec trans) {
        MTXScale(mMatrix, scale.x, scale.y, scale.z);
        MTXTransApply(mMatrix, mMatrix, trans.x, trans.y, trans.z);
    }

    operator Mtx &() {
        return mMatrix;
    }

    operator const Mtx &() const {
        return mMatrix;
    }

    const f32 &operator()(u32 x, u32 y) const {
        return mMatrix[x][y];
    }

    f32 &operator()(u32 x, u32 y) {
        return mMatrix[x][y];
    }

    GSmtx &operator=(const GSmtx &other) {
        MTXCopy(other, *this);
        return *this;
    }

    GSmtx operator*(const GSmtx &other) const {
        GSmtx result;
        MTXConcat(mMatrix, other, result);
        return result;
    }

    GSmtx &operator*=(const GSmtx &other) {
        *this = *this * other;
        return *this;
    }

    GSvec operator*(const GSvec &vec) const {
        GSvec result;
        MTXMultVec(mMatrix, &vec, &result);
        return result;
    }

    void multVec(const GSvec &src, GSvec &dst) const {
        MTXMultVec(mMatrix, &src, &dst);
    }

    void multVecSR(const GSvec &src, GSvec &dst) const {
        MTXMultVecSR(mMatrix, &src, &dst);
    }

    GSvec multVecSR(const GSvec &vec) const {
        GSvec result;
        MTXMultVecSR(mMatrix, &vec, &result);
        return result;
    }

    GSmtx inverse() const {
        GSmtx result;
        MTXInverse(mMatrix, result);
        return result;
    }

    void setTrans(f32 x, f32 y, f32 z) {
        MTXTrans(mMatrix, x, y, z);
    }

    void setIdentity() {
        MTXIdentity(mMatrix);
    }

    void setRotRad(char axis, f32 rad) {
        MTXRotRad(mMatrix, axis, rad);
    }

    void rotate(char axis, f32 rad) {
        GSmtx rotation;
        rotation.setRotRad(axis, rad);
        preConcat(rotation);
    }

    void setRotAxisRad(const GSvec &axis, f32 rad) {
        MTXRotAxisRad(mMatrix, &axis, rad);
    }

    void lightPerspective(f32 fovY, f32 aspect, f32 scaleS, f32 scaleT, f32 transS, f32 transT) {
        MTXLightPerspective(mMatrix, fovY, aspect, scaleS, scaleT, transS, transT);
    }

    void lightFrustum(f32 t, f32 b, f32 l, f32 r, f32 n, f32 scaleS, f32 scaleT, f32 transS, f32 transT) {
        MTXLightFrustum(mMatrix, t, b, l, r, n, scaleS, scaleT, transS, transT);
    }

    void lightOrtho(f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT) {
        MTXLightOrtho(mMatrix, t, b, l, r, scaleS, scaleT, transS, transT);
    }

    void lookAt(const GSvec &camPos, const GSvec &camUp, const GSvec &target) {
        MTXLookAt(mMatrix, &camPos, &camUp, &target);
    }

    GSvec getScale() const {
        GSvec scale;
        scale.x =
            safe_sqrt(mMatrix[0][0] * mMatrix[0][0] + mMatrix[1][0] * mMatrix[1][0] + mMatrix[2][0] * mMatrix[2][0]);
        scale.y =
            safe_sqrt(mMatrix[0][1] * mMatrix[0][1] + mMatrix[1][1] * mMatrix[1][1] + mMatrix[2][1] * mMatrix[2][1]);
        scale.z =
            safe_sqrt(mMatrix[0][2] * mMatrix[0][2] + mMatrix[1][2] * mMatrix[1][2] + mMatrix[2][2] * mMatrix[2][2]);
        return scale;
    }

    GSvec getColumn(int col) const {
        GSvec vec;
        vec.x = mMatrix[0][col];
        vec.y = mMatrix[1][col];
        vec.z = mMatrix[2][col];
        return vec;
    }

    GSvec getTrans() const {
        GSvec trans;
        trans.x = mMatrix[0][3];
        trans.y = mMatrix[1][3];
        trans.z = mMatrix[2][3];
        return trans;
    }

    GSquat getRotation() const {
        GSmtx copy(*this);

        GSvec scale = copy.getScale();

        f32 x;
        if (scale.x > -EPSILON && scale.x < EPSILON) {
            x = (scale.x < 0.f) ? -EPSILON : EPSILON;
        } else {
            x = scale.x;
        }

        f32 y;
        if (scale.y > -EPSILON && scale.y < EPSILON) {
            y = (scale.y < 0.f) ? -EPSILON : EPSILON;
        } else {
            y = scale.y;
        }

        f32 z;
        if (scale.z > -EPSILON && scale.z < EPSILON) {
            z = (scale.z < 0.f) ? -EPSILON : EPSILON;
        } else {
            z = scale.z;
        }

        MTXScaleApply(copy, copy, 1.f / x, 1.f / y, 1.f / z);

        GSquat rotation;
        QUATMtx(&rotation, copy);

        return rotation;
    }

    GSmtx transpose() const {
        GSmtx result;
        MTXTranspose(mMatrix, result);
        return result;
    }

    GSmtx invXpose() const {
        GSmtx result;
        MTXInvXpose(mMatrix, result);
        return result;
    }

    void scale(const GSvec &vec) {
        MTXScaleApply(mMatrix, mMatrix, vec.x, vec.y, vec.z);
    }

    GSmtx scaleApply(f32 scale) const {
        GSmtx result;
        MTXScaleApply(mMatrix, result, scale, scale, scale);
        return result;
    }

    GSmtx &preConcat(const GSmtx &other) {
        MTXConcat(other, mMatrix, mMatrix);
        return *this;
    }

    void clearTranslation() {
        mMatrix[0][3] = 0.f;
        mMatrix[1][3] = 0.f;
        mMatrix[2][3] = 0.f;
    }

    void setQuat(const GSquat &quat) {
        MTXQuat(mMatrix, &quat);
    }

    void setScale(const GSvec &vec) {
        MTXScale(mMatrix, vec.x, vec.y, vec.z);
    }

    // translate(f32, f32, f32) or translate(-vec) loads the components in a
    // different order (GSmaterial::fn_801E9C74).
    void translateInv(const GSvec &vec) {
        MTXTransApply(mMatrix, mMatrix, -vec.x, -vec.y, -vec.z);
    }

    void translate(const GSvec &vec) {
        MTXTransApply(mMatrix, mMatrix, vec.x, vec.y, vec.z);
    }
};

// Name from XD's map: GSmath/GSmtx44.o, and P7GSmtx44 in a project.o
// function's mangled name.
// size: 0x40
struct GSmtx44 {
    /* 0x00 */ Mtx44 mMatrix;

    const f32 &operator()(u32 x, u32 y) const {
        return mMatrix[x][y];
    }

    f32 &operator()(u32 x, u32 y) {
        return mMatrix[x][y];
    }
};

// GSmtx44.cpp; names from XD's map (GSmath/GSmtx44.o)
void GSmtx44Frustum(GSmtx44 *m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void GSmtx44Ortho(GSmtx44 *m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void GSmtx44Perspective(GSmtx44 *m, f32 fovY, f32 aspect, f32 n, f32 f);

// TODO(samm) Name? Move?
struct GSboundingBox {
    /* 0x00 */ GSvec mMin;
    /* 0x0C */ GSvec mMax;
    /* 0x18 */ GSmtx *mTransform;

    GSboundingBox() : mMin(1e38f, 1e38f, 1e38f), mMax(-1e38f, -1e38f, -1e38f), mTransform() {}
    GSboundingBox(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1) : mMin(x0, y0, z0), mMax(x1, y1, z1), mTransform() {}
};

namespace GSmath {

extern GSvec sXAxis;
extern GSvec sYAxis;
extern GSvec sZAxis;

// GSboundingBox.cpp
// TODO Name; returns the eight corners of aabb
GSvec *fn_80220AF0(const GSboundingBox *aabb);
GSvec calcBoundingBoxCenter(const GSboundingBox *aabb);
void expandBoundingBox(GSboundingBox *dst, const GSboundingBox *src);
u32 fn_80220B18(GSboundingBox *arg0);

// GSeuler.cpp
void eulerToQuat(GSquat *quat, GSvec *euler);

// GSrand.cpp
u32 *getRandSeed();
void initRand();

// GStrig.cpp
void initCosTable();
f32 cos(f32 x);
f32 sin(f32 x);

// GSquat.cpp
void rotateVecByQuat(GSvec *p, GSquat *r);

// GSmathInit.cpp
void init();

}; // namespace GSmath
