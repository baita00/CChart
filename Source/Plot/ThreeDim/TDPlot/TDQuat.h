/*============================================================================*/
/*  TDQuat.h  --  Minimal quaternion helpers for the 3D plot view orientation  */
/*                                                                            */
/*  [P1-E] Replaces the legacy Euler-angle view (m_pfAngle[3]) with a single  */
/*  orientation quaternion so the orbit interaction is gimbal-lock free and    */
/*  numerically stable. All angles are in DEGREES to match the legacy code.    */
/*  Quaternion layout: (x, y, z, w) with w = scalar (real) part.               */
/*============================================================================*/
#pragma once

#include <math.h>

// Build a unit quaternion from a rotation of `angleDeg` about a UNIT axis (ax,ay,az).
inline void TDQuatFromAxisAngle(GLfloat ax, GLfloat ay, GLfloat az,
                                GLfloat angleDeg, GLfloat q[4])
{
    const GLfloat h = angleDeg * (GLfloat)3.14159265358979323846 * 0.5f / 180.0f;
    const GLfloat s = (GLfloat)sin(h);
    q[0] = ax * s;
    q[1] = ay * s;
    q[2] = az * s;
    q[3] = (GLfloat)cos(h);
}

// Hamilton product: out = a (x) b  (apply b first, then a). out may alias a or b.
inline void TDQuatMul(const GLfloat a[4], const GLfloat b[4], GLfloat out[4])
{
    const GLfloat aw = a[3], ax = a[0], ay = a[1], az = a[2];
    const GLfloat bw = b[3], bx = b[0], by = b[1], bz = b[2];
    out[0] = aw*bx + ax*bw + ay*bz - az*by;
    out[1] = aw*by - ax*bz + ay*bw + az*bx;
    out[2] = aw*bz + ax*by - ay*bx + az*bw;
    out[3] = aw*bw - ax*bx - ay*by - az*bz;
}

inline void TDQuatNormalize(GLfloat q[4])
{
    const GLfloat n = (GLfloat)sqrt(q[0]*q[0] + q[1]*q[1] + q[2]*q[2] + q[3]*q[3]);
    if (n > 1e-12f) { q[0] /= n; q[1] /= n; q[2] /= n; q[3] /= n; }
}

// OpenGL column-major 4x4 rotation matrix from a quaternion.
inline void TDQuatToMatrix(const GLfloat q[4], GLfloat m[16])
{
    const GLfloat x = q[0], y = q[1], z = q[2], w = q[3];
    const GLfloat xx = x*x, yy = y*y, zz = z*z;
    const GLfloat xy = x*y, xz = x*z, yz = y*z;
    const GLfloat wx = w*x, wy = w*y, wz = w*z;
    // column 0
    m[0]  = 1.0f - 2.0f*(yy + zz);
    m[1]  = 2.0f*(xy + wz);
    m[2]  = 2.0f*(xz - wy);
    m[3]  = 0.0f;
    // column 1
    m[4]  = 2.0f*(xy - wz);
    m[5]  = 1.0f - 2.0f*(xx + zz);
    m[6]  = 2.0f*(yz + wx);
    m[7]  = 0.0f;
    // column 2
    m[8]  = 2.0f*(xz + wy);
    m[9]  = 2.0f*(yz - wx);
    m[10] = 1.0f - 2.0f*(xx + yy);
    m[11] = 0.0f;
    // column 3 (no translation)
    m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
}

// Build a quaternion from the legacy Euler sequence
//   glRotatef(X); glRotatef(Z); glRotatef(Y)  =>  q = qx(X) * qz(Z) * qy(Y)
inline void TDQuatFromEulerXYZ(GLfloat axDeg, GLfloat ayDeg, GLfloat azDeg, GLfloat q[4])
{
    GLfloat qx[4], qz[4], qy[4], tmp[4];
    TDQuatFromAxisAngle(1.0f, 0.0f, 0.0f, axDeg, qx);
    TDQuatFromAxisAngle(0.0f, 0.0f, 1.0f, azDeg, qz);
    TDQuatFromAxisAngle(0.0f, 1.0f, 0.0f, ayDeg, qy);
    TDQuatMul(qx, qz, tmp);   // qx * qz
    TDQuatMul(tmp, qy, q);    // (qx*qz) * qy
    TDQuatNormalize(q);
}

// Inverse of TDQuatFromEulerXYZ: extract (X, Y, Z) [deg] in the same Rx*Rz*Ry
// convention. Used only at the serialization boundary so the on-disk 3D-plot
// format (3 legacy Euler angles) is preserved across versions.
inline void TDQuatToEulerXYZ(const GLfloat q[4], GLfloat ea[3])
{
    const GLfloat x = q[0], y = q[1], z = q[2], w = q[3];
    const GLfloat R01 = 2.0f*(x*y - w*z);               // = -sin(Z)
    const GLfloat R00 = 1.0f - 2.0f*(y*y + z*z);
    const GLfloat R02 = 2.0f*(x*z + w*y);
    const GLfloat R11 = 1.0f - 2.0f*(x*x + z*z);
    const GLfloat R21 = 2.0f*(y*z + w*x);
    const GLfloat cZ = (GLfloat)sqrt(R00*R00 + R02*R02);
    const GLfloat k  = 180.0f / (GLfloat)3.14159265358979323846;
    ea[2] = (GLfloat)atan2(-R01, cZ) * k;               // Z (restricted to [-90,90])
    if (cZ > 1e-6f)
    {
        ea[1] = (GLfloat)atan2(R02, R00) * k;           // Y
        ea[0] = (GLfloat)atan2(R21, R11) * k;           // X
    }
    else
    {
        ea[0] = 0.0f; ea[1] = 0.0f;                     // gimbal lock: free DOF collapsed
    }
}

// Default view orientation, EXACTLY matching the legacy Euler default
// (-90, 5, -100) so the initial 3D view is bit-identical to pre-quaternion code.
inline void TDQuatDefault(GLfloat q[4])
{
    TDQuatFromEulerXYZ(-90.0f, 5.0f, -100.0f, q);
}
