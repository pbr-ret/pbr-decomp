// Imported from doldecomp/ogws (CC0), src/revolution/GX/GXDraw.c
#include <math.h>
#include <revolution/gx.h>

// ogws uses a single-precision pi here
#undef M_PI
#define M_PI 3.141592653589793f

#define SQRT1_3 0.57735026f

// +1 for null terminator
static GXVtxDescList vcd[GX_VA_MAX_ATTR + 1];
static GXVtxAttrFmtList vat[GX_VA_MAX_ATTR + 1];

static inline void Normalize(f32 *v) {
    f32 length = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);

    v[0] /= length;
    v[1] /= length;
    v[2] /= length;
}

static void Subdivide(u8 depth, f32 *v0, f32 *v1, f32 *v2) {
    f32 v01[3], v12[3], v20[3];
    u32 i;

    if (depth == 0) {
        GXBegin(GX_TRIANGLES, GX_VTXFMT3, 3);
        {
            GXPosition3f32(v0[0], v0[1], v0[2]);
            GXNormal3f32(v0[0], v0[1], v0[2]);
            GXPosition3f32(v1[0], v1[1], v1[2]);
            GXNormal3f32(v1[0], v1[1], v1[2]);
            GXPosition3f32(v2[0], v2[1], v2[2]);
            GXNormal3f32(v2[0], v2[1], v2[2]);
        }
        GXEnd();
        return;
    }

    for (i = 0; i < 3; i++) {
        v01[i] = v0[i] + v1[i];
        v12[i] = v1[i] + v2[i];
        v20[i] = v2[i] + v0[i];
    }

    Normalize(v01);
    Normalize(v12);
    Normalize(v20);

    Subdivide(depth - 1, v0, v01, v20);
    Subdivide(depth - 1, v1, v12, v01);
    Subdivide(depth - 1, v2, v20, v12);
    Subdivide(depth - 1, v01, v12, v20);
}

void GXDrawCylinder(u8 sides) {
    // Unit-circle vertices
    f32 vx[100];
    f32 vy[100];

    f32 z, zn;
    f32 sectorAngle;
    s32 i;

    // Radius in both directions
    z = 1.0f;
    zn = -z;

    // Backup VAT/VCD
    GXGetVtxDescv(vcd);
    GXGetVtxAttrFmtv(GX_VTXFMT3, vat);

    // Set custom VAT/VCD
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_NRM, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);

    // Calculate vertices
    for (i = 0; i <= sides; i++) {
        sectorAngle = 2.0f * i * M_PI / sides;
        vx[i] = cosf(sectorAngle);
        vy[i] = sinf(sectorAngle);
    }

    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT3, (sides + 1) * 2);
    {
        for (i = 0; i <= sides; i++) {
            GXPosition3f32(vx[i], vy[i], zn);
            GXPosition3f32(vx[i], vy[i], 0.0f);
            GXPosition3f32(vx[i], vy[i], z);
            GXPosition3f32(vx[i], vy[i], 0.0f);
        }
    }
    GXEnd();

    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT3, sides + 2);
    {
        GXPosition3f32(0.0f, 0.0f, z);
        GXPosition3f32(0.0f, 0.0f, 1.0f);

        for (i = 0; i <= sides; i++) {
            GXPosition3f32(vx[i], -vy[i], z);
            GXPosition3f32(0.0f, 0.0f, 1.0f);
        }
    }
    GXEnd();

    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT3, sides + 2);
    {
        GXPosition3f32(0.0f, 0.0f, zn);
        GXPosition3f32(0.0f, 0.0f, -1.0f);

        for (i = 0; i <= sides; i++) {
            GXPosition3f32(vx[i], vy[i], zn);
            GXPosition3f32(0.0f, 0.0f, -1.0f);
        }
    }
    GXEnd();

    // Restore old VAT/VCD
    GXSetVtxDescv(vcd);
    GXSetVtxAttrFmtv(GX_VTXFMT3, vat);
}

void GXDrawTorus(f32 rc, u8 numc, u8 numt) {
    GXAttrType tex0, tex0_copy;
    s32 ring, side;
    s32 i, j, k;
    f32 s, t;
    f32 x, y, z;
    f32 twoPi, rt;

    rt = 1.0f - rc;
    twoPi = 2.0f * M_PI;

    // Check texcoord attributes
    GXGetVtxDesc(GX_VA_TEX0, &tex0);

    // Backup VAT/VCD
    GXGetVtxDescv(vcd);
    GXGetVtxAttrFmtv(GX_VTXFMT3, vat);

    // Set custom VAT/VCD
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_NRM, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);

    // Setup texcoord VAT/VCD if enabled
    if (tex0 != GX_NONE) {
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    }

    for (i = 0; i < numc; i++) {
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT3, (numt + 1) * 2);
        {
            tex0_copy = tex0;

            for (j = 0; j <= numt; j++) {
                side = j % numt;

                for (k = 1; k >= 0; k--) {
                    ring = i + k;
                    s = ring % numc;
                    t = side;

                    x = (rt - rc * cosf(s * twoPi / numc)) * cosf(t * twoPi / numt);
                    y = (rt - rc * cosf(s * twoPi / numc)) * sinf(t * twoPi / numt);
                    z = rc * sinf(s * twoPi / numc);
                    GXPosition3f32(x, y, z);

                    x = -cosf(t * twoPi / numt) * cosf(s * twoPi / numc);
                    y = -sinf(t * twoPi / numt) * cosf(s * twoPi / numc);
                    z = sinf(s * twoPi / numc);
                    GXNormal3f32(x, y, z);

                    if (tex0_copy != GX_NONE) {
                        GXTexCoord2f32((f32)ring / numc, (f32)j / numt);
                    }
                }
            }
        }
        GXEnd();
    }

    // Restore old VAT/VCD
    GXSetVtxDescv(vcd);
    GXSetVtxAttrFmtv(GX_VTXFMT3, vat);
}

void GXDrawSphere(u32 stacks, u32 sectors) {
    GXAttrType tex0, tex0_copy;
    f32 radius;
    f32 stackStep, sectorStep;
    f32 stackAngle, stackAngleNext;
    f32 now_xy, next_xy;
    f32 now_z, next_z;
    f32 sectorAngle;
    f32 cosv, sinv;
    int i, j;

    stackStep = M_PI / stacks;
    sectorStep = 2 * M_PI / sectors;
    radius = 1.0f;

    // Check texcoord attributes
    GXGetVtxDesc(GX_VA_TEX0, &tex0);

    // Backup VAT/VCD
    GXGetVtxDescv(vcd);
    GXGetVtxAttrFmtv(GX_VTXFMT3, vat);

    // Set custom VAT/VCD
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_NRM, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);

    // Setup texcoord VAT/VCD if enabled
    if (tex0 != GX_NONE) {
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    }

    for (i = 0; i < (int)stacks; i++) {
        stackAngle = i * stackStep;
        stackAngleNext = stackAngle + stackStep;

        now_xy = radius * sinf(stackAngle);
        next_xy = radius * sinf(stackAngleNext);
        now_z = radius * cosf(stackAngle);
        next_z = radius * cosf(stackAngleNext);

        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT3, (sectors + 1) * 2);
        {
            tex0_copy = tex0;

            for (j = 0; j <= (int)sectors; j++) {
                sectorAngle = j * sectorStep;
                cosv = cosf(sectorAngle);
                sinv = sinf(sectorAngle);

                // Vertex 2 position
                GXPosition3f32(cosv * next_xy, sinv * next_xy, next_z);
                // Vertex 2 normal
                GXPosition3f32(cosv * next_xy / radius, sinv * next_xy / radius, next_z / radius);

                // Vertex 2 texcoord (S,T)
                if (tex0_copy != GX_NONE) {
                    GXTexCoord2f32((f32)j / sectors, (f32)(i + 1) / stacks);
                }

                // Vertex 1 position
                GXPosition3f32(cosv * now_xy, sinv * now_xy, now_z);
                // Vertex 1 normal
                GXPosition3f32(cosv * now_xy / radius, sinv * now_xy / radius, now_z / radius);

                // Vertex 1 texcoord (S,T)
                if (tex0_copy != GX_NONE) {
                    GXTexCoord2f32((f32)j / sectors, (f32)i / stacks);
                }
            }
        }
        GXEnd();
    }

    // Restore old VAT/VCD
    GXSetVtxDescv(vcd);
    GXSetVtxAttrFmtv(GX_VTXFMT3, vat);
}

static void GXDrawCubeFace(
    f32 nx, f32 ny, f32 nz, f32 tx, f32 ty, f32 tz, f32 bx, f32 by, f32 bz, GXAttrType nbt, GXAttrType tex0) {
    GXPosition3f32(SQRT1_3 * (nx + tx + bx), SQRT1_3 * (ny + ty + by), SQRT1_3 * (nz + tz + bz));
    GXNormal3f32(nx, ny, nz);
    if (nbt != GX_NONE) {
        GXNormal3f32(tx, ty, tz);
        GXNormal3f32(bx, by, bz);
    }
    if (tex0 != GX_NONE) {
        GXTexCoord2s8(1, 1);
    }

    GXPosition3f32(SQRT1_3 * (nx - tx + bx), SQRT1_3 * (ny - ty + by), SQRT1_3 * (nz - tz + bz));
    GXNormal3f32(nx, ny, nz);
    if (nbt != GX_NONE) {
        GXNormal3f32(tx, ty, tz);
        GXNormal3f32(bx, by, bz);
    }
    if (tex0 != GX_NONE) {
        GXTexCoord2s8(0, 1);
    }

    GXPosition3f32(SQRT1_3 * (nx - tx - bx), SQRT1_3 * (ny - ty - by), SQRT1_3 * (nz - tz - bz));
    GXNormal3f32(nx, ny, nz);
    if (nbt != GX_NONE) {
        GXNormal3f32(tx, ty, tz);
        GXNormal3f32(bx, by, bz);
    }
    if (tex0 != GX_NONE) {
        GXTexCoord2s8(0, 0);
    }

    GXPosition3f32(SQRT1_3 * (nx + tx - bx), SQRT1_3 * (ny + ty - by), SQRT1_3 * (nz + tz - bz));
    GXNormal3f32(nx, ny, nz);
    if (nbt != GX_NONE) {
        GXNormal3f32(tx, ty, tz);
        GXNormal3f32(bx, by, bz);
    }
    if (tex0 != GX_NONE) {
        GXTexCoord2s8(1, 0);
    }
}

void GXDrawCube(void) {
    GXAttrType nbt, tex0;

    // Check binormal and texcoord attributes
    GXGetVtxDesc(GX_VA_NBT, &nbt);
    GXGetVtxDesc(GX_VA_TEX0, &tex0);

    // Backup VAT/VCD
    GXGetVtxDescv(vcd);
    GXGetVtxAttrFmtv(GX_VTXFMT3, vat);

    // Set custom VAT/VCD
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_NRM, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);

    // Setup binormal VAT/VCD if enabled
    if (nbt != GX_NONE) {
        GXSetVtxDesc(GX_VA_NBT, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_NBT, GX_NRM_NBT, GX_F32, 0);
    }

    // Setup texcoord VAT/VCD if enabled
    if (tex0 != GX_NONE) {
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_TEX0, GX_TEX_ST, GX_S8, 0);
    }

    GXBegin(GX_QUADS, GX_VTXFMT3, 6 * 4);
    {
        GXDrawCubeFace(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f, nbt, tex0);
        GXDrawCubeFace(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, -1.0f, nbt, tex0);
        GXDrawCubeFace(0.0f, -1.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, nbt, tex0);
        GXDrawCubeFace(0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f, 0.0f, nbt, tex0);
        GXDrawCubeFace(0.0f, 0.0f, -1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f, 0.0f, nbt, tex0);
        GXDrawCubeFace(0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, nbt, tex0);
    }
    GXEnd();

    // Restore old VAT/VCD
    GXSetVtxDescv(vcd);
    GXSetVtxAttrFmtv(GX_VTXFMT3, vat);
}

static u32 dodecaFaces[12][5] = {
    { 0, 12, 10, 11, 16},
    { 1, 17,  8,  9, 13},
    { 2, 14,  9,  8, 18},
    { 3, 19, 11, 10, 15},
    { 4, 14,  2,  3, 15},
    { 5, 12,  0,  1, 13},
    { 6, 17,  1,  0, 16},
    { 7, 19,  3,  2, 18},
    { 8, 17,  6,  7, 18},
    { 9, 14,  4,  5, 13},
    {10, 12,  5,  4, 15},
    {11, 19,  7,  6, 16},
};

static f32 dodecaVertices[20][3] = {
    {-0.809015f,       0.0f,  0.309015f},
    {-0.809015f,       0.0f, -0.309015f},
    { 0.809015f,       0.0f, -0.309015f},
    { 0.809015f,       0.0f,  0.309015f},
    { 0.309015f, -0.809015f,       0.0f},
    {-0.309015f, -0.809015f,       0.0f},
    {-0.309015f,  0.809015f,       0.0f},
    { 0.309015f,  0.809015f,       0.0f},
    {      0.0f,  0.309015f, -0.809015f},
    {      0.0f, -0.309015f, -0.809015f},
    {      0.0f, -0.309015f,  0.809015f},
    {      0.0f,  0.309015f,  0.809015f},
    {     -0.5f,      -0.5f,       0.5f},
    {     -0.5f,      -0.5f,      -0.5f},
    {      0.5f,      -0.5f,      -0.5f},
    {      0.5f,      -0.5f,       0.5f},
    {     -0.5f,       0.5f,       0.5f},
    {     -0.5f,       0.5f,      -0.5f},
    {      0.5f,       0.5f,      -0.5f},
    {      0.5f,       0.5f,       0.5f},
};

static inline void Subtract(const f32 *lhs, const f32 *rhs, f32 *difference) {
    difference[0] = lhs[0] - rhs[0];
    difference[1] = lhs[1] - rhs[1];
    difference[2] = lhs[2] - rhs[2];
}

static inline void CrossProduct(const f32 *lhs, const f32 *rhs, f32 *product) {
    // The product may be one of the operands
    f32 result[3];

    result[0] = lhs[1] * rhs[2] - lhs[2] * rhs[1];
    result[1] = lhs[2] * rhs[0] - lhs[0] * rhs[2];
    result[2] = lhs[0] * rhs[1] - lhs[1] * rhs[0];

    product[0] = result[0];
    product[1] = result[1];
    product[2] = result[2];
}

static inline void DrawVertex(const f32 *position, const f32 *normal) {
    GXPosition3f32(position[0], position[1], position[2]);
    GXNormal3f32(normal[0], normal[1], normal[2]);
}

void GXDrawDodeca(void) {
    f32 edge1[3], edge0[3], normal[3];
    u32 i;

    // Backup VAT/VCD
    GXGetVtxDescv(vcd);
    GXGetVtxAttrFmtv(GX_VTXFMT3, vat);

    // Set custom VAT/VCD
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_NRM, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);

    for (i = 0; i < 12; i++) {
        f32 *v0 = dodecaVertices[dodecaFaces[i][0]];
        f32 *v1 = dodecaVertices[dodecaFaces[i][1]];
        f32 *v2 = dodecaVertices[dodecaFaces[i][2]];

        Subtract(v2, v1, edge1);
        Subtract(v0, v1, edge0);
        CrossProduct(edge1, edge0, normal);
        Normalize(normal);

        GXBegin(GX_TRIANGLEFAN, GX_VTXFMT3, 5);
        {
            f32 *v4 = dodecaVertices[dodecaFaces[i][4]];
            f32 *v3;

            DrawVertex(v4, normal);
            v3 = dodecaVertices[dodecaFaces[i][3]];
            DrawVertex(v3, normal);
            DrawVertex(v2, normal);
            DrawVertex(v1, normal);
            DrawVertex(v0, normal);
        }
        GXEnd();
    }

    // Restore old VAT/VCD
    GXSetVtxDescv(vcd);
    GXSetVtxAttrFmtv(GX_VTXFMT3, vat);
}

static f32 octaVertices[6][3] = {
    { 1.0f,  0.0f,  0.0f},
    {-1.0f,  0.0f,  0.0f},
    { 0.0f,  1.0f,  0.0f},
    { 0.0f, -1.0f,  0.0f},
    { 0.0f,  0.0f,  1.0f},
    { 0.0f,  0.0f, -1.0f},
};

static u8 octaFaces[8][3] = {
    {0, 4, 2},
    {1, 2, 4},
    {0, 3, 4},
    {1, 4, 3},
    {0, 2, 5},
    {1, 5, 2},
    {0, 5, 3},
    {1, 3, 5},
};

static inline void SubdivideOctaFace(u8 face, u8 depth) {
    Subdivide(depth,
              octaVertices[octaFaces[face][0]],
              octaVertices[octaFaces[face][1]],
              octaVertices[octaFaces[face][2]]);
}

void GXDrawOctahedron(void) {
    s32 i;

    // Backup VAT/VCD
    GXGetVtxDescv(vcd);
    GXGetVtxAttrFmtv(GX_VTXFMT3, vat);

    // Set custom VAT/VCD
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_NRM, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);

    for (i = 7; i >= 0; i--) {
        SubdivideOctaFace(i, 0);
    }

    // Restore old VAT/VCD
    GXSetVtxDescv(vcd);
    GXSetVtxAttrFmtv(GX_VTXFMT3, vat);
}

static f32 icosaVertices[12][3] = {
    {-0.5257311f,        0.0f,  0.8506508f},
    { 0.5257311f,        0.0f,  0.8506508f},
    {-0.5257311f,        0.0f, -0.8506508f},
    { 0.5257311f,        0.0f, -0.8506508f},
    {       0.0f,  0.8506508f,  0.5257311f},
    {       0.0f,  0.8506508f, -0.5257311f},
    {       0.0f, -0.8506508f,  0.5257311f},
    {       0.0f, -0.8506508f, -0.5257311f},
    { 0.8506508f,  0.5257311f,        0.0f},
    {-0.8506508f,  0.5257311f,        0.0f},
    { 0.8506508f, -0.5257311f,        0.0f},
    {-0.8506508f, -0.5257311f,        0.0f},
};

static u8 icosaFaces[20][3] = {
    { 0,  4,  1},
    { 0,  9,  4},
    { 9,  5,  4},
    { 4,  5,  8},
    { 4,  8,  1},
    { 8, 10,  1},
    { 8,  3, 10},
    { 5,  3,  8},
    { 5,  2,  3},
    { 2,  7,  3},
    { 7, 10,  3},
    { 7,  6, 10},
    { 7, 11,  6},
    {11,  0,  6},
    { 0,  1,  6},
    { 6,  1, 10},
    { 9,  0, 11},
    { 9, 11,  2},
    { 9,  2,  5},
    { 7,  2, 11},
};

static inline void SubdivideIcosaFace(u8 face, u8 depth) {
    Subdivide(depth,
              icosaVertices[icosaFaces[face][0]],
              icosaVertices[icosaFaces[face][1]],
              icosaVertices[icosaFaces[face][2]]);
}

void GXDrawIcosahedron(void) {
    s32 i;

    // Backup VAT/VCD
    GXGetVtxDescv(vcd);
    GXGetVtxAttrFmtv(GX_VTXFMT3, vat);

    // Set custom VAT/VCD
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_NRM, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);

    for (i = 19; i >= 0; i--) {
        SubdivideIcosaFace(i, 0);
    }

    // Restore old VAT/VCD
    GXSetVtxDescv(vcd);
    GXSetVtxAttrFmtv(GX_VTXFMT3, vat);
}

void GXDrawSphere1(u8 depth) {
    s32 i;

    // Backup VAT/VCD
    GXGetVtxDescv(vcd);
    GXGetVtxAttrFmtv(GX_VTXFMT3, vat);

    // Set custom VAT/VCD
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_NRM, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);

    for (i = 19; i >= 0; i--) {
        SubdivideIcosaFace(i, depth);
    }

    // Restore old VAT/VCD
    GXSetVtxDescv(vcd);
    GXSetVtxAttrFmtv(GX_VTXFMT3, vat);
}
