// rosenau_splash.h - Rosenau Productions 3D studio intro for SDL2 + OpenGL 3.3 core games.
//
// Drop-in, header-only. The logo is a real 3D model (chrome ROSENAU, neon PRODUCTIONS, neon triangles, joystick)
// baked into rosenau_mesh.inc (keep it beside this file). Sound (chime, boom, whooshes, clicks) is synthesized at
// start, so there are no data files.
//
// Use: include in ONE .cpp, then right after the GL context exists (and before the game opens its own audio device):
//     rosenau::playSplash(window);          // returns false if the player closed the window during the intro
// Any key / mouse button / pad button skips it (after the first 0.3 s). ROSENAU_SPLASH=0 in the environment turns it
// off (handy while testing). It restores the GL state it touches and frees everything when done.
//
// Lower level (tools/rosenau_preview.cpp uses it to film the intro):
//     rosenau::Splash s; s.init(); s.render(t, w, h, fbo); ... s.audio(); s.shutdown();
#pragma once
#if __has_include(<SDL2/SDL.h>)
#include <SDL2/SDL.h>
#else
#include <SDL.h>
#endif
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

namespace rosenau {

#include "rosenau_mesh.inc"

namespace gl {
typedef unsigned int E; typedef unsigned int U; typedef int I; typedef float F; typedef char C; typedef ptrdiff_t SZ; typedef unsigned char B;
#define RSP_GLFN(ret, name, args) typedef ret (*name##_t) args; static name##_t name;
RSP_GLFN(void, GenVertexArrays, (I, U*)) RSP_GLFN(void, BindVertexArray, (U)) RSP_GLFN(void, DeleteVertexArrays, (I, const U*))
RSP_GLFN(void, GenBuffers, (I, U*)) RSP_GLFN(void, BindBuffer, (E, U)) RSP_GLFN(void, BufferData, (E, SZ, const void*, E))
RSP_GLFN(void, DeleteBuffers, (I, const U*)) RSP_GLFN(void, VertexAttribPointer, (U, I, E, B, I, const void*))
RSP_GLFN(void, EnableVertexAttribArray, (U)) RSP_GLFN(U, CreateShader, (E)) RSP_GLFN(void, ShaderSource, (U, I, const C* const*, const I*))
RSP_GLFN(void, CompileShader, (U)) RSP_GLFN(void, GetShaderiv, (U, E, I*)) RSP_GLFN(void, GetShaderInfoLog, (U, I, I*, C*))
RSP_GLFN(U, CreateProgram, ()) RSP_GLFN(void, AttachShader, (U, U)) RSP_GLFN(void, BindAttribLocation, (U, U, const C*))
RSP_GLFN(void, LinkProgram, (U)) RSP_GLFN(void, GetProgramiv, (U, E, I*)) RSP_GLFN(void, GetProgramInfoLog, (U, I, I*, C*))
RSP_GLFN(void, DeleteShader, (U)) RSP_GLFN(void, DeleteProgram, (U)) RSP_GLFN(void, UseProgram, (U))
RSP_GLFN(I, GetUniformLocation, (U, const C*)) RSP_GLFN(void, Uniform1f, (I, F)) RSP_GLFN(void, Uniform1i, (I, I))
RSP_GLFN(void, Uniform2f, (I, F, F)) RSP_GLFN(void, Uniform3f, (I, F, F, F)) RSP_GLFN(void, Uniform1fv, (I, I, const F*))
RSP_GLFN(void, UniformMatrix4fv, (I, I, B, const F*)) RSP_GLFN(void, DrawElements, (E, I, E, const void*))
RSP_GLFN(void, DrawArrays, (E, I, I)) RSP_GLFN(void, Viewport, (I, I, I, I)) RSP_GLFN(void, ClearColor, (F, F, F, F))
RSP_GLFN(void, Clear, (U)) RSP_GLFN(void, Enable, (E)) RSP_GLFN(void, Disable, (E)) RSP_GLFN(void, DepthMask, (B))
RSP_GLFN(void, DepthFunc, (E)) RSP_GLFN(void, BlendFunc, (E, E)) RSP_GLFN(void, GenFramebuffers, (I, U*))
RSP_GLFN(void, BindFramebuffer, (E, U)) RSP_GLFN(void, FramebufferTexture2D, (E, E, E, U, I))
RSP_GLFN(void, FramebufferRenderbuffer, (E, E, E, U)) RSP_GLFN(void, GenRenderbuffers, (I, U*))
RSP_GLFN(void, BindRenderbuffer, (E, U)) RSP_GLFN(void, RenderbufferStorageMultisample, (E, I, E, I, I))
RSP_GLFN(void, RenderbufferStorage, (E, E, I, I)) RSP_GLFN(void, BlitFramebuffer, (I, I, I, I, I, I, I, I, U, E))
RSP_GLFN(void, GenTextures, (I, U*)) RSP_GLFN(void, BindTexture, (E, U)) RSP_GLFN(void, TexImage2D, (E, I, I, I, I, I, E, E, const void*))
RSP_GLFN(void, TexParameteri, (E, E, I)) RSP_GLFN(void, ActiveTexture, (E)) RSP_GLFN(void, DeleteTextures, (I, const U*))
RSP_GLFN(void, DeleteFramebuffers, (I, const U*)) RSP_GLFN(void, DeleteRenderbuffers, (I, const U*))
RSP_GLFN(E, CheckFramebufferStatus, (E)) RSP_GLFN(void, GetIntegerv, (E, I*)) RSP_GLFN(B, IsEnabled, (E))
RSP_GLFN(void, BufferSubData, (E, SZ, SZ, const void*)) RSP_GLFN(E, GetError, ())
#undef RSP_GLFN
enum : E { TRIANGLES = 4, POINTS = 0, UNSIGNED_SHORT = 0x1403, UNSIGNED_INT = 0x1405, FLOAT = 0x1406, SHORT = 0x1402,
    BYTE = 0x1400, UNSIGNED_BYTE = 0x1401, ARRAY_BUFFER = 0x8892, ELEMENT_ARRAY_BUFFER = 0x8893, STATIC_DRAW = 0x88E4,
    DYNAMIC_DRAW = 0x88E8, VERTEX_SHADER = 0x8B31, FRAGMENT_SHADER = 0x8B30, COMPILE_STATUS = 0x8B81, LINK_STATUS = 0x8B82,
    DEPTH_TEST = 0x0B71, BLEND = 0x0BE2, CULL_FACE = 0x0B44, SCISSOR_TEST = 0x0C11, PROGRAM_POINT_SIZE = 0x8642,
    LEQUAL = 0x0203, LESS = 0x0201, ONE = 1, ZERO = 0, SRC_ALPHA = 0x0302, ONE_MINUS_SRC_ALPHA = 0x0303,
    FRAMEBUFFER = 0x8D40, READ_FRAMEBUFFER = 0x8CA8, DRAW_FRAMEBUFFER = 0x8CA9, RENDERBUFFER = 0x8D41,
    COLOR_ATTACHMENT0 = 0x8CE0, DEPTH_ATTACHMENT = 0x8D00, DEPTH_COMPONENT24 = 0x81A6, RGBA16F = 0x881A, RGBA = 0x1908,
    TEXTURE_2D = 0x0DE1, TEXTURE0 = 0x84C0, TEXTURE_MIN_FILTER = 0x2801, TEXTURE_MAG_FILTER = 0x2800, LINEAR = 0x2601,
    TEXTURE_WRAP_S = 0x2802, TEXTURE_WRAP_T = 0x2803, CLAMP_TO_EDGE = 0x812F, COLOR_BUFFER_BIT = 0x4000,
    DEPTH_BUFFER_BIT = 0x0100, FRAMEBUFFER_COMPLETE = 0x8CD5, MAX_SAMPLES = 0x8D57, FRAMEBUFFER_BINDING = 0x8CA6,
    VIEWPORT = 0x0BA2, CURRENT_PROGRAM = 0x8B8D, VERTEX_ARRAY_BINDING = 0x85B5, ACTIVE_TEXTURE = 0x84E0,
    TEXTURE_BINDING_2D = 0x8069, FRAMEBUFFER_SRGB = 0x8DB9 };
static bool load() {
    bool ok = true;
#define L(n) n = (n##_t)SDL_GL_GetProcAddress("gl" #n); if (!n) { ok = false; fprintf(stderr, "rosenau splash: no gl" #n "\n"); }
    L(GenVertexArrays) L(BindVertexArray) L(DeleteVertexArrays) L(GenBuffers) L(BindBuffer) L(BufferData) L(DeleteBuffers)
    L(VertexAttribPointer) L(EnableVertexAttribArray) L(CreateShader) L(ShaderSource) L(CompileShader) L(GetShaderiv)
    L(GetShaderInfoLog) L(CreateProgram) L(AttachShader) L(BindAttribLocation) L(LinkProgram) L(GetProgramiv)
    L(GetProgramInfoLog) L(DeleteShader) L(DeleteProgram) L(UseProgram) L(GetUniformLocation) L(Uniform1f) L(Uniform1i)
    L(Uniform2f) L(Uniform3f) L(Uniform1fv) L(UniformMatrix4fv) L(DrawElements) L(DrawArrays) L(Viewport) L(ClearColor)
    L(Clear) L(Enable) L(Disable) L(DepthMask) L(DepthFunc) L(BlendFunc) L(GenFramebuffers) L(BindFramebuffer)
    L(FramebufferTexture2D) L(FramebufferRenderbuffer) L(GenRenderbuffers) L(BindRenderbuffer)
    L(RenderbufferStorageMultisample) L(RenderbufferStorage) L(BlitFramebuffer) L(GenTextures) L(BindTexture) L(TexImage2D)
    L(TexParameteri) L(ActiveTexture) L(DeleteTextures) L(DeleteFramebuffers) L(DeleteRenderbuffers)
    L(CheckFramebufferStatus) L(GetIntegerv) L(IsEnabled) L(BufferSubData) L(GetError)
#undef L
    return ok;
}
} // namespace gl

// ---------------------------------------------------------------- small math
struct M4 { float m[16]; };
static inline M4 mId() { M4 r{}; r.m[0] = r.m[5] = r.m[10] = r.m[15] = 1; return r; }
static inline M4 mMul(const M4& a, const M4& b) { M4 r{}; for (int c = 0; c < 4; c++) for (int rr = 0; rr < 4; rr++) { float s = 0; for (int k = 0; k < 4; k++) s += a.m[k * 4 + rr] * b.m[c * 4 + k]; r.m[c * 4 + rr] = s; } return r; }
static inline M4 mT(float x, float y, float z) { M4 r = mId(); r.m[12] = x; r.m[13] = y; r.m[14] = z; return r; }
static inline M4 mS(float s) { M4 r = mId(); r.m[0] = r.m[5] = r.m[10] = s; return r; }
static inline M4 mRX(float a) { M4 r = mId(); float c = cosf(a), s = sinf(a); r.m[5] = c; r.m[6] = s; r.m[9] = -s; r.m[10] = c; return r; }
static inline M4 mRY(float a) { M4 r = mId(); float c = cosf(a), s = sinf(a); r.m[0] = c; r.m[2] = -s; r.m[8] = s; r.m[10] = c; return r; }
static inline M4 mRZ(float a) { M4 r = mId(); float c = cosf(a), s = sinf(a); r.m[0] = c; r.m[1] = s; r.m[4] = -s; r.m[5] = c; return r; }
static inline M4 mPersp(float fovy, float asp, float n, float f) { M4 r{}; float t = 1.f / tanf(fovy / 2); r.m[0] = t / asp; r.m[5] = t; r.m[10] = (f + n) / (n - f); r.m[11] = -1; r.m[14] = 2 * f * n / (n - f); return r; }
static inline M4 mLook(float ex, float ey, float ez, float cx, float cy, float cz) {
    float fx = cx - ex, fy = cy - ey, fz = cz - ez, fl = sqrtf(fx * fx + fy * fy + fz * fz); fx /= fl; fy /= fl; fz /= fl;
    float sx = fy * 0 - fz * 1, sy = fz * 0 - fx * 0, sz = fx * 1 - fy * 0, sl = sqrtf(sx * sx + sy * sy + sz * sz); sx /= sl; sy /= sl; sz /= sl;
    float ux = sy * fz - sz * fy, uy = sz * fx - sx * fz, uz = sx * fy - sy * fx;
    M4 r = mId(); r.m[0] = sx; r.m[4] = sy; r.m[8] = sz; r.m[1] = ux; r.m[5] = uy; r.m[9] = uz; r.m[2] = -fx; r.m[6] = -fy; r.m[10] = -fz;
    r.m[12] = -(sx * ex + sy * ey + sz * ez); r.m[13] = -(ux * ex + uy * ey + uz * ez); r.m[14] = fx * ex + fy * ey + fz * ez; return r;
}
static inline float clamp01(float x) { return x < 0 ? 0 : x > 1 ? 1 : x; }
static inline float smooth(float x) { x = clamp01(x); return x * x * (3 - 2 * x); }
static inline float easeOutCubic(float x) { x = clamp01(x); float u = 1 - x; return 1 - u * u * u; }
static inline float easeOutBack(float x) { x = clamp01(x); const float c1 = 1.70158f, c3 = c1 + 1; float u = x - 1; return 1 + c3 * u * u * u + c1 * u * u; }
static inline float easeOutElastic(float x) { x = clamp01(x); if (x == 0 || x == 1) return x; return powf(2, -10 * x) * sinf((x * 10 - 0.75f) * 2.0944f) + 1; }

// ---------------------------------------------------------------- timeline (seconds)
static const float DURATION = 6.6f;
static const float LOGO_SCALE = 0.70f;   // how big the logo sits on screen (Chris, 15 Dec: 70%)
static const float T_IGNITE = 2.05f;
static const int NGROUPS = 22;   // 0-6 ROSENAU letters, 7-17 PRODUCTIONS letters, 18 outer triangle, 19 inner, 20 base, 21 stick+ball
static inline float letterStart(int i) { return 0.20f + i * 0.13f; }
static inline float prodStart(int j) { return 1.20f + j * 0.035f; }
static const float BASE_T = 1.30f, STICK_T = 1.55f, WIGGLE_T = 3.25f, GLINT_T = 2.55f, STAR_T = 2.95f, FADE_T = 5.75f;
static const float PIVOT_Y = 1.11f, PIVOT_Z = 0.35f;
static inline float wiggleAngle(float t) { float u = t - WIGGLE_T; if (u < 0 || u > 1.4f) return 0; return 0.30f * sinf(u * 6.2832f * 2.1f) * expf(-u * 3.0f); }

// ---------------------------------------------------------------- shaders
static const char* VS_MESH = R"(
layout(location=0) in vec3 aP; layout(location=1) in vec3 aN; layout(location=2) in vec3 aA;
uniform mat4 uVP; uniform mat4 uG[22]; uniform float uQ;
out vec3 vP; out vec3 vN; out vec3 vL; flat out int vMat; flat out int vGrp; out float vS;
void main(){ int g=int(aA.y+0.5); vec3 p=aP*uQ; vec4 w=uG[g]*vec4(p,1.0); vP=w.xyz; vN=normalize(mat3(uG[g])*aN); vL=p;
  vMat=int(aA.x+0.5); vGrp=g; vS=aA.z/255.0; gl_Position=uVP*w; })";
static const char* FS_MESH = R"(
in vec3 vP; in vec3 vN; in vec3 vL; flat in int vMat; flat in int vGrp; in float vS;
uniform vec3 uCam; uniform float uNeon; uniform float uGlint; uniform float uVis[22]; uniform float uDraw[22];
out vec4 o;
vec3 chromeRamp(float t){            // the logo's chrome: deep blue top, white horizon, purple then pink bottom
  vec3 c;
  if(t>0.52){ float k=clamp((t-0.52)/0.48,0.0,1.0); c=mix(vec3(0.78,0.90,1.00),vec3(0.06,0.12,0.50),pow(k,0.55)); }
  else { float k=clamp((0.52-t)/0.52,0.0,1.0); c=mix(vec3(0.20,0.04,0.38),vec3(0.95,0.18,0.70),smoothstep(0.0,0.75,k)); c=mix(c,vec3(1.0,0.72,0.95),smoothstep(0.8,1.0,k)); }
  c+=vec3(1.0)*exp(-pow((t-0.52)*30.0,2.0))*0.9;   // bright horizon line
  return c;
}
void main(){
  if(vS>uDraw[vGrp]) discard;
  vec3 N=normalize(vN); if(!gl_FrontFacing) N=-N; vec3 V=normalize(uCam-vP); vec3 R=reflect(-V,N);
  float fr=pow(1.0-max(dot(N,V),0.0),3.0);
  vec3 L=normalize(vec3(-0.4,0.7,0.6)); float dif=max(dot(N,L),0.0); float spec=pow(max(dot(R,L),0.0),60.0);
  vec3 c;
  if(vMat==0){                        // chrome letters
    float h=(vL.y+0.55)/1.0;          // 0 bottom .. 1 top of the letters
    float t=h+R.y*0.25+(N.z<0.6?0.15*N.y:0.0);
    c=chromeRamp(t);
    if(abs(N.z)<0.6) c=c*0.25+vec3(0.04,0.07,0.25)+vec3(0.5,0.15,0.45)*max(-N.y,0.0)*0.5+vec3(0.3,0.5,1.0)*max(N.y,0.0)*0.3;   // sides: darker steel, pink underside
    c+=spec*1.5;
    float gx=vP.x+vP.y*0.55-uGlint; c+=vec3(1.0,0.95,1.0)*exp(-gx*gx*9.0)*2.2;
  } else if(vMat==1||vMat==2){        // neon tubes / outlines
    vec3 base=vMat==1?vec3(1.0,0.12,0.72):vec3(0.10,0.85,1.0);
    float core=pow(max(dot(N,V),0.0),2.0);
    c=base*(0.5+0.55*core)*uNeon+vec3(1.0)*core*0.06*uNeon; if(vGrp<18) c*=(vMat==1?0.55:1.0);
  } else if(vMat==3){                 // joystick base: dark glossy plastic with a cyan rim
    c=vec3(0.03,0.04,0.10)+vec3(0.08,0.12,0.25)*dif+vec3(0.10,0.85,1.0)*fr*0.9*uNeon+spec*0.6;
  } else if(vMat==4){                 // pink glossy ball / button
    c=vec3(0.95,0.10,0.62)*(0.25+0.85*dif)+vec3(1.0,0.2,0.7)*0.35*uNeon+spec*2.5+vec3(1.0,0.6,0.9)*fr*0.6;
  } else {                            // cyan glossy stick
    c=vec3(0.15,0.80,1.0)*(0.35+0.8*dif)+vec3(0.1,0.85,1.0)*0.4*uNeon+spec*2.0;
  }
  o=vec4(c*uVis[vGrp],1.0);
})";
static const char* VS_PT = R"(
layout(location=0) in vec4 aP; layout(location=1) in vec4 aC;
uniform mat4 uVP; uniform float uPx; out vec4 vC; flat out float vK;
void main(){ gl_Position=uVP*vec4(aP.xyz,1.0); gl_PointSize=clamp(aP.w*uPx/gl_Position.w,1.0,256.0); vC=aC; vK=aC.a; })";
static const char* FS_PT = R"(
in vec4 vC; flat in float vK; out vec4 o;
void main(){ vec2 d=gl_PointCoord*2.0-1.0; float r=length(d); float a;
  if(vK>1.5){ a=exp(-abs(d.x)*30.0)*exp(-abs(d.y)*1.6)+exp(-abs(d.y)*30.0)*exp(-abs(d.x)*1.6)+exp(-r*r*40.0)*2.0; }  // lens star
  else a=exp(-r*r*5.0)-0.0067;
  if(a<=0.0) discard; o=vec4(vC.rgb*a,1.0); })";
static const char* VS_FS = R"(
out vec2 vUV; void main(){ vec2 p=vec2((gl_VertexID<<1)&2, gl_VertexID&2); vUV=p; gl_Position=vec4(p*2.0-1.0,0.0,1.0); })";
static const char* FS_BRIGHT = R"(
in vec2 vUV; uniform sampler2D uT; uniform vec2 uTx; out vec4 o;
void main(){ vec3 c=vec3(0.0); for(int i=-1;i<=1;i++) for(int j=-1;j<=1;j++) c+=texture(uT,vUV+vec2(i,j)*uTx).rgb; c/=9.0;
  float l=max(c.r,max(c.g,c.b)); o=vec4(c*smoothstep(0.7,1.6,l),1.0); })";
static const char* FS_BLUR = R"(
in vec2 vUV; uniform sampler2D uT; uniform vec2 uD; out vec4 o;
void main(){ float w[5]=float[](0.227,0.194,0.121,0.054,0.016); vec3 c=texture(uT,vUV).rgb*w[0];
  for(int i=1;i<5;i++){ c+=texture(uT,vUV+uD*float(i)).rgb*w[i]; c+=texture(uT,vUV-uD*float(i)).rgb*w[i]; } o=vec4(c,1.0); })";
static const char* FS_COMP = R"(
in vec2 vUV; uniform sampler2D uS; uniform sampler2D uB1; uniform sampler2D uB2; uniform float uFlash; uniform float uFade; uniform float uAb;
out vec4 o;
vec3 aces(vec3 x){ return clamp((x*(2.51*x+0.03))/(x*(2.43*x+0.59)+0.14),0.0,1.0); }
void main(){
  vec2 d=(vUV-0.5)*uAb;
  vec3 s=vec3(texture(uS,vUV+d).r,texture(uS,vUV).g,texture(uS,vUV-d).b);
  vec3 b=texture(uB1,vUV).rgb*0.6+texture(uB2,vUV).rgb*0.8;
  vec3 c=s+b; c=aces(c*0.95); c+=vec3(uFlash);
  float v=1.0-0.35*dot(vUV-0.5,vUV-0.5)*2.0; c*=v;
  o=vec4(pow(c,vec3(1.0/1.0))*uFade,1.0);
})";

// ---------------------------------------------------------------- audio synthesis (48 kHz stereo)
struct Synth {
    static const int SR = 48000;
    std::vector<float> L, R; unsigned rs = 12345;
    float rnd() { rs = rs * 1664525u + 1013904223u; return ((rs >> 8) & 0xFFFF) / 32768.f - 1.f; }
    void put(int i, float v, float pan) { if (i < 0 || i >= (int)L.size()) return; float gl = sqrtf((1 - pan) * 0.5f) * 1.414f, gr = sqrtf((1 + pan) * 0.5f) * 1.414f; L[i] += v * gl; R[i] += v * gr; }
    static float nf(float m) { return 440.f * powf(2.f, (m - 69) / 12.f); }
    void bell(float t0, float f, float len, float dec, float bright, float pan, float g) {
        static const float ra[5] = {1, 2.0f, 2.76f, 5.4f, 8.93f}, am[5] = {1, 0.5f, 0.35f, 0.2f, 0.12f}, dd[5] = {1, 0.6f, 0.35f, 0.18f, 0.1f};
        int i0 = (int)(t0 * SR), n = (int)(len * SR);
        for (int i = 0; i < n; i++) { float x = (float)i / SR, s = 0; for (int k = 0; k < 5; k++) s += am[k] * (k >= 2 ? bright : 1) * sinf(6.28318f * f * ra[k] * x) * expf(-x / (dec * dd[k]));
            put(i0 + i, s * fminf(x / 0.002f, 1) * g, pan); }
    }
    void swish(float t0, float len, float f0, float f1, float pan, float g) {   // band-ish noise sweep
        int i0 = (int)(t0 * SR), n = (int)(len * SR); float lp = 0, lp2 = 0;
        for (int i = 0; i < n; i++) { float u = (float)i / n; float c = (f0 + (f1 - f0) * u) / SR * 6.28f; if (c > 0.9f) c = 0.9f;
            lp += c * (rnd() - lp); lp2 += c * (lp - lp2); float e = sinf(3.14159f * u); e = e * e * (1 - u * 0.3f); put(i0 + i, (lp - lp2) * 3.0f * e * g, pan); }
    }
    void build() {
        int n = (int)(DURATION * SR); L.assign(n, 0); R.assign(n, 0);
        // dark pad that swells under the build-up, then the bright chord pad after ignition
        auto pad = [&](float t0, float len, const float* notes, int nn, float att, float rel, float g, float cut0, float cut1) {
            int i0 = (int)(t0 * SR), m = (int)(len * SR); float lp[2] = {0, 0}; float ph[8][3] = {};
            for (int i = 0; i < m; i++) { float x = (float)i / SR, s = 0;
                for (int k = 0; k < nn; k++) for (int d = 0; d < 3; d++) { ph[k][d] += nf(notes[k]) * (1 + (d - 1) * 0.004f) / SR; ph[k][d] -= floorf(ph[k][d]); s += 2 * ph[k][d] - 1; }
                s /= nn * 3; float c = cut0 + (cut1 - cut0) * (float)i / m; lp[0] += c * (s - lp[0]); lp[1] += c * (lp[0] - lp[1]);
                float e = fminf(x / att, 1) * fminf((len - x) / rel, 1); put(i0 + i, lp[1] * e * g, 0); }
        };
        const float p1[5] = {45, 52, 57, 60, 64}, p2[6] = {41, 53, 57, 60, 64, 67};
        pad(0.0f, T_IGNITE + 0.05f, p1, 5, 1.2f, 0.06f, 0.55f, 0.01f, 0.10f);
        pad(T_IGNITE, DURATION - T_IGNITE, p2, 6, 0.02f, 1.2f, 0.65f, 0.07f, 0.04f);
        // each ROSENAU letter whooshes in and lands with a soft thump; PRODUCTIONS ticks in
        for (int i = 0; i < 7; i++) { float pan = (i - 3) / 3.5f; swish(letterStart(i), 0.55f, 300, 5000, pan, 0.35f);
            int i0 = (int)((letterStart(i) + 0.55f) * SR); for (int k = 0; k < SR / 8; k++) { float x = (float)k / SR; put(i0 + k, sinf(6.283f * (90 + 200 * expf(-x / 0.01f)) * x) * expf(-x / 0.04f) * 0.35f, pan); } }
        for (int j = 0; j < 11; j++) { int i0 = (int)((prodStart(j) + 0.3f) * SR); float pan = (j - 5) / 6.f;
            for (int k = 0; k < SR / 20; k++) { float x = (float)k / SR; put(i0 + k, sinf(6.283f * (2200 + j * 110) * x) * expf(-x / 0.01f) * 0.10f, pan); } }
        // riser into the ignition
        { int i0 = (int)(0.7f * SR), m = (int)((T_IGNITE - 0.7f) * SR); float lp = 0, ph = 0;
          for (int i = 0; i < m; i++) { float u = (float)i / m; float c = 0.005f + 0.3f * u * u; lp += c * (rnd() - lp); ph += 200 * powf(8, u) / SR;
              put(i0 + i, (lp * 1.4f + sinf(6.283f * ph) * 0.25f) * u * u, 0); } }
        // ignition: sub boom + noise burst + the chime chord with a little arpeggio echo
        { int i0 = (int)(T_IGNITE * SR); float ph = 0, lp = 0;
          for (int i = 0; i < SR * 3 / 2; i++) { float x = (float)i / SR; ph += (38 + 60 * expf(-x / 0.06f)) / SR; put(i0 + i, sinf(6.283f * ph) * expf(-x / 0.45f) * 0.9f, 0); }
          for (int i = 0; i < SR / 2; i++) { float x = (float)i / SR; lp += 0.25f * (rnd() - lp); put(i0 + i, lp * expf(-x / 0.07f) * 0.8f, 0); } }
        const float ch[5] = {72, 76, 79, 84, 86}, chp[5] = {-0.4f, 0.3f, -0.2f, 0.5f, -0.5f};
        for (int k = 0; k < 5; k++) bell(T_IGNITE, nf(ch[k]), 3.6f, 1.6f, 1.0f, chp[k], 0.16f);
        const float ar[4] = {84, 88, 91, 96}, arp[4] = {-0.6f, 0.6f, -0.3f, 0.3f};
        for (int k = 0; k < 4; k++) bell(T_IGNITE + 0.18f + k * 0.09f, nf(ar[k]), 2.0f, 0.8f, 0.6f, arp[k], 0.07f);
        // chrome glint shimmer (left to right) and the sparkle "ting"
        { int i0 = (int)(GLINT_T * SR), m = (int)(0.7f * SR); float lp = 0;
          for (int i = 0; i < m; i++) { float u = (float)i / m, nz = rnd(); lp += 0.2f * (nz - lp); float e = sinf(3.14159f * u); put(i0 + i, (nz - lp) * e * e * 0.14f, -0.8f + 1.6f * u); } }
        bell(STAR_T + 0.05f, nf(103), 1.5f, 0.5f, 0.4f, 0.2f, 0.10f); bell(STAR_T + 0.12f, nf(108), 1.5f, 0.4f, 0.4f, -0.1f, 0.07f);
        // joystick clicks at the ends of each swing
        for (int k = 0; k < 4; k++) { float tt = WIGGLE_T + (0.25f + 0.5f * k) / 2.1f; int i0 = (int)(tt * SR); float g = 0.35f * expf(-k * 0.5f), pan = k % 2 ? 0.4f : -0.4f;
            for (int i = 0; i < SR / 25; i++) { float x = (float)i / SR; put(i0 + i, (rnd() * 0.5f + sinf(6.283f * 1800 * x)) * expf(-x / 0.006f) * g, pan); } }
        // reverb: 4 combs + 2 allpasses per side (Schroeder), then fade + soft limiter
        auto verb = [&](std::vector<float>& ch, int off) {
            const int cl[4] = {1557 + off, 1617 + off, 1491 + off, 1422 + off}; const int al[2] = {225 + off / 2, 556 + off / 2};
            std::vector<float> out(ch.size(), 0); std::vector<float> buf[4]; int pos[4] = {}; float lpv[4] = {};
            for (int k = 0; k < 4; k++) buf[k].assign(cl[k] * 2, 0);
            for (size_t i = 0; i < ch.size(); i++) { float s = 0; for (int k = 0; k < 4; k++) { float y = buf[k][pos[k]]; lpv[k] = y * 0.7f + lpv[k] * 0.3f;
                buf[k][pos[k]] = ch[i] + lpv[k] * 0.86f; pos[k] = (pos[k] + 1) % buf[k].size(); s += y; } out[i] = s * 0.25f; }
            for (int a = 0; a < 2; a++) { std::vector<float> b(al[a], 0); int p = 0; for (size_t i = 0; i < out.size(); i++) { float bo = b[p]; float y = -out[i] * 0.5f + bo; b[p] = out[i] + bo * 0.5f; p = (p + 1) % al[a]; out[i] = y; } }
            for (size_t i = 0; i < ch.size(); i++) ch[i] += out[i] * 0.55f;
        };
        verb(L, 0); verb(R, 23);
        float pk = 1e-6f; for (size_t i = 0; i < L.size(); i++) pk = fmaxf(pk, fmaxf(fabsf(L[i]), fabsf(R[i])));
        for (size_t i = 0; i < L.size(); i++) { float t = (float)i / SR, f = clamp01((DURATION - t) / 0.85f);
            L[i] = tanhf(L[i] / pk * 2.2f) / tanhf(2.2f) * 0.92f * f; R[i] = tanhf(R[i] / pk * 2.2f) / tanhf(2.2f) * 0.92f * f; }
    }
};

// ---------------------------------------------------------------- the splash
struct Splash {
    gl::U vao = 0, vbo[4] = {}, ibo = 0, progMesh = 0, progPt = 0, progBright = 0, progBlur = 0, progComp = 0, ptVao = 0, ptVbo = 0, fsVao = 0;
    gl::U msFbo = 0, msColor = 0, msDepth = 0, sceneFbo = 0, sceneTex = 0, bFbo[4] = {}, bTex[4] = {};
    int fbW = 0, fbH = 0, samples = 4; float fadeMul = 1;
    Synth snd;
    struct P { float x, y, z, vx, vy, vz, life, max, size, r, g, b, kind; };
    std::vector<P> parts; unsigned prs = 777; float lastT = -1; bool burst[20] = {};
    float prand() { prs = prs * 1664525u + 1013904223u; return ((prs >> 8) & 0xFFFF) / 65535.f; }

    static gl::U compile(const char* vs, const char* fs) {
        auto sh = [](gl::E type, const char* src) { const char* srcs[2] = {"#version 330 core\n", src}; gl::U s = gl::CreateShader(type); gl::ShaderSource(s, 2, srcs, nullptr); gl::CompileShader(s);
            gl::I ok = 0; gl::GetShaderiv(s, gl::COMPILE_STATUS, &ok); if (!ok) { char log[2048]; gl::GetShaderInfoLog(s, 2048, nullptr, log); fprintf(stderr, "rosenau splash shader: %s\n", log); } return s; };
        gl::U p = gl::CreateProgram(), a = sh(gl::VERTEX_SHADER, vs), b = sh(gl::FRAGMENT_SHADER, fs); gl::AttachShader(p, a); gl::AttachShader(p, b); gl::LinkProgram(p);
        gl::I ok = 0; gl::GetProgramiv(p, gl::LINK_STATUS, &ok); if (!ok) { char log[2048]; gl::GetProgramInfoLog(p, 2048, nullptr, log); fprintf(stderr, "rosenau splash link: %s\n", log); p = 0; }
        gl::DeleteShader(a); gl::DeleteShader(b); return p;
    }
    bool init(bool withAudio = true) {
        if (!gl::load()) return false;
        progMesh = compile(VS_MESH, FS_MESH); progPt = compile(VS_PT, FS_PT); progBright = compile(VS_FS, FS_BRIGHT);
        progBlur = compile(VS_FS, FS_BLUR); progComp = compile(VS_FS, FS_COMP);
        if (!progMesh || !progPt || !progBright || !progBlur || !progComp) return false;
        gl::GenVertexArrays(1, &vao); gl::BindVertexArray(vao); gl::GenBuffers(3, vbo);
        gl::BindBuffer(gl::ARRAY_BUFFER, vbo[0]); gl::BufferData(gl::ARRAY_BUFFER, sizeof(RSP_POS), RSP_POS, gl::STATIC_DRAW);
        gl::VertexAttribPointer(0, 3, gl::SHORT, 0, 0, nullptr); gl::EnableVertexAttribArray(0);
        gl::BindBuffer(gl::ARRAY_BUFFER, vbo[1]); gl::BufferData(gl::ARRAY_BUFFER, sizeof(RSP_NRM), RSP_NRM, gl::STATIC_DRAW);
        gl::VertexAttribPointer(1, 3, gl::BYTE, 1, 0, nullptr); gl::EnableVertexAttribArray(1);
        gl::BindBuffer(gl::ARRAY_BUFFER, vbo[2]); gl::BufferData(gl::ARRAY_BUFFER, sizeof(RSP_ATTR), RSP_ATTR, gl::STATIC_DRAW);
        gl::VertexAttribPointer(2, 3, gl::UNSIGNED_BYTE, 0, 0, nullptr); gl::EnableVertexAttribArray(2);
        gl::GenBuffers(1, &ibo); gl::BindBuffer(gl::ELEMENT_ARRAY_BUFFER, ibo); gl::BufferData(gl::ELEMENT_ARRAY_BUFFER, sizeof(RSP_IDX), RSP_IDX, gl::STATIC_DRAW);
        gl::GenVertexArrays(1, &ptVao); gl::BindVertexArray(ptVao); gl::GenBuffers(1, &ptVbo); gl::BindBuffer(gl::ARRAY_BUFFER, ptVbo);
        gl::BufferData(gl::ARRAY_BUFFER, 4096 * 8 * sizeof(float), nullptr, gl::DYNAMIC_DRAW);
        gl::VertexAttribPointer(0, 4, gl::FLOAT, 0, 8 * sizeof(float), nullptr); gl::EnableVertexAttribArray(0);
        gl::VertexAttribPointer(1, 4, gl::FLOAT, 0, 8 * sizeof(float), (void*)(4 * sizeof(float))); gl::EnableVertexAttribArray(1);
        gl::GenVertexArrays(1, &fsVao);
        gl::BindVertexArray(0);
        if (withAudio) snd.build();
        return true;
    }
    void makeTargets(int w, int h) {
        if (w == fbW && h == fbH) return; freeTargets(); fbW = w; fbH = h;
        gl::I maxS = 0; gl::GetIntegerv(gl::MAX_SAMPLES, &maxS); samples = maxS < 4 ? maxS : 4; if (samples < 1) samples = 0;
        gl::GenFramebuffers(1, &msFbo); gl::BindFramebuffer(gl::FRAMEBUFFER, msFbo);
        gl::GenRenderbuffers(1, &msColor); gl::BindRenderbuffer(gl::RENDERBUFFER, msColor); gl::RenderbufferStorageMultisample(gl::RENDERBUFFER, samples, gl::RGBA16F, w, h);
        gl::FramebufferRenderbuffer(gl::FRAMEBUFFER, gl::COLOR_ATTACHMENT0, gl::RENDERBUFFER, msColor);
        gl::GenRenderbuffers(1, &msDepth); gl::BindRenderbuffer(gl::RENDERBUFFER, msDepth); gl::RenderbufferStorageMultisample(gl::RENDERBUFFER, samples, gl::DEPTH_COMPONENT24, w, h);
        gl::FramebufferRenderbuffer(gl::FRAMEBUFFER, gl::DEPTH_ATTACHMENT, gl::RENDERBUFFER, msDepth);
        auto tex = [](gl::U& t, int tw, int th) { gl::GenTextures(1, &t); gl::BindTexture(gl::TEXTURE_2D, t); gl::TexImage2D(gl::TEXTURE_2D, 0, gl::RGBA16F, tw, th, 0, gl::RGBA, gl::FLOAT, nullptr);
            gl::TexParameteri(gl::TEXTURE_2D, gl::TEXTURE_MIN_FILTER, gl::LINEAR); gl::TexParameteri(gl::TEXTURE_2D, gl::TEXTURE_MAG_FILTER, gl::LINEAR);
            gl::TexParameteri(gl::TEXTURE_2D, gl::TEXTURE_WRAP_S, gl::CLAMP_TO_EDGE); gl::TexParameteri(gl::TEXTURE_2D, gl::TEXTURE_WRAP_T, gl::CLAMP_TO_EDGE); };
        tex(sceneTex, w, h); gl::GenFramebuffers(1, &sceneFbo); gl::BindFramebuffer(gl::FRAMEBUFFER, sceneFbo); gl::FramebufferTexture2D(gl::FRAMEBUFFER, gl::COLOR_ATTACHMENT0, gl::TEXTURE_2D, sceneTex, 0);
        // bloom: [0],[1] at 1/4 size, [2],[3] at 1/8 size
        for (int k = 0; k < 4; k++) { int d = k < 2 ? 4 : 8; tex(bTex[k], w / d > 1 ? w / d : 1, h / d > 1 ? h / d : 1);
            gl::GenFramebuffers(1, &bFbo[k]); gl::BindFramebuffer(gl::FRAMEBUFFER, bFbo[k]); gl::FramebufferTexture2D(gl::FRAMEBUFFER, gl::COLOR_ATTACHMENT0, gl::TEXTURE_2D, bTex[k], 0); }
    }
    void freeTargets() {
        if (!fbW) return; gl::DeleteFramebuffers(1, &msFbo); gl::DeleteRenderbuffers(1, &msColor); gl::DeleteRenderbuffers(1, &msDepth);
        gl::DeleteFramebuffers(1, &sceneFbo); gl::DeleteTextures(1, &sceneTex); gl::DeleteFramebuffers(4, bFbo); gl::DeleteTextures(4, bTex); fbW = fbH = 0;
    }
    void shutdown() {
        freeTargets(); gl::DeleteBuffers(3, vbo); gl::DeleteBuffers(1, &ibo); gl::DeleteBuffers(1, &ptVbo);
        gl::DeleteVertexArrays(1, &vao); gl::DeleteVertexArrays(1, &ptVao); gl::DeleteVertexArrays(1, &fsVao);
        for (gl::U p : {progMesh, progPt, progBright, progBlur, progComp}) if (p) gl::DeleteProgram(p);
    }
    // where each group sits at time t (and how visible it is)
    void groups(float t, M4* G, float* vis, float* draw) {
        for (int g = 0; g < NGROUPS; g++) { G[g] = mId(); vis[g] = 1; draw[g] = 2; }
        for (int i = 0; i < 7; i++) {   // ROSENAU: each letter flies in from far behind, spinning, and lands with a little overshoot
            float u = (t - letterStart(i)) / 0.62f, e = easeOutBack(u), x0 = RSP_LCX[i];
            float z = -(1 - easeOutCubic(u)) * 30.f, spin = (1 - easeOutCubic(u)) * 6.2832f * 1.25f;
            G[i] = mMul(mT(0, 0, z), mMul(mT(x0, 0, 0), mMul(mRY(spin), mMul(mRX((1 - e) * 0.6f), mT(-x0, 0, 0)))));
            vis[i] = smooth(u * 2.5f);
        }
        for (int j = 0; j < 11; j++) {  // PRODUCTIONS: letters flip up into place, left to right
            float u = (t - prodStart(j)) / 0.45f, e = easeOutBack(u);
            G[7 + j] = mMul(mT(0, -0.88f, 0), mMul(mRX((1 - e) * -1.6f), mT(0, 0.88f - (1 - e) * 0.3f, 0)));
            vis[7 + j] = smooth(u * 2.0f);
        }
        draw[18] = smooth((t - 0.55f) / 1.25f) * 1.02f; draw[19] = smooth((t - 0.75f) / 1.15f) * 1.02f;   // neon triangles draw out from the bottom point
        vis[18] = vis[19] = t > 0.55f ? 1.f : 0.f;
        { float u = (t - BASE_T) / 0.5f, e = easeOutBack(u); G[20] = mMul(mT(0, PIVOT_Y - 0.16f, PIVOT_Z), mMul(mS(fmaxf(e, 0.001f)), mT(0, -(PIVOT_Y - 0.16f), -PIVOT_Z)));
          G[20] = mMul(mT(0, -(1 - easeOutCubic(u)) * 1.2f, 0), G[20]); vis[20] = smooth(u * 3); }
        { float u = (t - STICK_T) / 0.7f, e = easeOutElastic(u);
          M4 grow = mMul(mT(0, PIVOT_Y, PIVOT_Z), mMul(mS(fmaxf(e, 0.001f)), mT(0, -PIVOT_Y, -PIVOT_Z)));
          M4 tilt = mMul(mT(0, PIVOT_Y, PIVOT_Z), mMul(mRZ(wiggleAngle(t)), mMul(mRX(wiggleAngle(t - 0.08f) * 0.35f), mT(0, -PIVOT_Y, -PIVOT_Z))));
          G[21] = mMul(tilt, grow); vis[21] = smooth(u * 4); }
    }
    float neon(float t) {
        if (t < T_IGNITE) return 0.35f + 0.25f * smooth((t - 0.5f) / 1.5f);
        static const float fl[9] = {2.2f, 0.45f, 1.7f, 0.6f, 1.45f, 0.8f, 1.25f, 1.0f, 1.0f};
        int k = (int)((t - T_IGNITE) * 26); if (k < 9) return fl[k];
        return 1.0f + 0.06f * sinf((t - T_IGNITE) * 4.5f);
    }
    void camera(float t, float& ex, float& ey, float& ez, float& tx, float& ty) {
        float u = easeOutCubic(t / T_IGNITE);
        float yaw = (1 - u) * -0.55f + 0.06f * smooth((t - T_IGNITE) / 4.0f), pitch = (1 - u) * 0.18f - 0.02f;
        float dist = 15.5f - 5.4f * u - 0.5f * smooth((t - T_IGNITE) / 4.0f);
        dist /= LOGO_SCALE;
        tx = 0; ty = -0.05f; ex = tx + dist * sinf(yaw) * cosf(pitch); ey = ty + dist * sinf(pitch); ez = dist * cosf(yaw) * cosf(pitch);
    }
    void stepParticles(float t, const M4* G) {
        float dt = lastT < 0 ? 0 : t - lastT; if (dt < 0 || dt > 0.25f) { dt = 0; } lastT = t;
        auto add = [&](float x, float y, float z, float sp, int kind, float life, float size, bool up) {
            float th = prand() * 6.2832f, ph = (prand() - 0.5f) * 3.1416f; P p;
            p.x = x; p.y = y; p.z = z; p.vx = cosf(th) * cosf(ph) * sp; p.vy = sinf(ph) * sp + (up ? sp * 0.3f : 0); p.vz = sinf(th) * cosf(ph) * sp;
            p.life = p.max = life * (0.6f + 0.6f * prand()); p.size = size * (0.6f + 0.8f * prand());
            bool pink = prand() < 0.5f; p.r = pink ? 1.0f : 0.15f; p.g = pink ? 0.2f : 0.85f; p.b = 1.0f; if (kind == 1) { p.r = p.g = p.b = 1; }
            p.kind = (float)kind; parts.push_back(p); };
        for (int i = 0; i < 7; i++) { float tl = letterStart(i) + 0.45f; if (!burst[i] && t >= tl) { burst[i] = true; for (int k = 0; k < 22; k++) add(RSP_LCX[i], -0.05f, 0.3f, 2.0f + 2.5f * prand(), 0, 0.7f, 0.05f, true); } }
        if (!burst[10] && t >= T_IGNITE) { burst[10] = true; for (int k = 0; k < 260; k++) add((prand() - 0.5f) * 5.0f, (prand() - 0.5f) * 1.2f, 0.4f, 3.0f + 7.0f * prand(), prand() < 0.15f ? 1 : 0, 1.5f, 0.06f, false); }
        if (!burst[11] && t >= STAR_T) { burst[11] = true; P p{}; p.kind = 2; p.life = p.max = 0.8f; p.size = 2.6f; p.r = 1; p.g = 0.9f; p.b = 1; p.x = 1e9f; parts.push_back(p); }
        for (auto& p : parts) { p.life -= dt; if (p.kind == 2) continue; p.vy -= 2.5f * dt; float d = expf(-dt * 1.8f); p.vx *= d; p.vy *= d; p.vz *= d; p.x += p.vx * dt; p.y += p.vy * dt; p.z += p.vz * dt; }
        size_t w = 0; for (auto& p : parts) if (p.life > 0) parts[w++] = p; parts.resize(w);
        // the lens star rides on the ball's highlight
        for (auto& p : parts) if (p.kind == 2) { const M4& m = G[21]; float lx = -0.11f, ly = PIVOT_Y + 0.86f + 0.13f, lz = PIVOT_Z + 0.26f;
            p.x = m.m[0] * lx + m.m[4] * ly + m.m[8] * lz + m.m[12]; p.y = m.m[1] * lx + m.m[5] * ly + m.m[9] * lz + m.m[13]; p.z = m.m[2] * lx + m.m[6] * ly + m.m[10] * lz + m.m[14]; }
    }
    // draw the intro at time t into framebuffer `target` (0 = the window), w x h pixels
    void render(float t, int w, int h, gl::U target = 0) {
        makeTargets(w, h);
        M4 G[NGROUPS]; float vis[NGROUPS], draw[NGROUPS]; groups(t, G, vis, draw); stepParticles(t, G);
        float ex, ey, ez, tx, ty; camera(t, ex, ey, ez, tx, ty);
        M4 VP = mMul(mPersp(0.52f, (float)w / h, 0.3f, 120.f), mLook(ex, ey, ez, tx, ty, 0));
        if ((float)w / h < 1.5f) VP = mMul(mPersp(0.52f * 1.5f / ((float)w / h) * 0.95f, (float)w / h, 0.3f, 120.f), mLook(ex, ey, ez, tx, ty, 0));
        gl::BindFramebuffer(gl::FRAMEBUFFER, msFbo); gl::Viewport(0, 0, w, h);
        gl::ClearColor(0, 0, 0, 1); gl::Clear(gl::COLOR_BUFFER_BIT | gl::DEPTH_BUFFER_BIT);
        gl::Enable(gl::DEPTH_TEST); gl::DepthFunc(gl::LEQUAL); gl::DepthMask(1); gl::Disable(gl::BLEND); gl::Disable(gl::CULL_FACE); gl::Disable(gl::SCISSOR_TEST);
        gl::UseProgram(progMesh);
        gl::UniformMatrix4fv(gl::GetUniformLocation(progMesh, "uVP"), 1, 0, VP.m);
        gl::UniformMatrix4fv(gl::GetUniformLocation(progMesh, "uG"), NGROUPS, 0, G[0].m);
        gl::Uniform1f(gl::GetUniformLocation(progMesh, "uQ"), 1.f / 4000.f);
        gl::Uniform3f(gl::GetUniformLocation(progMesh, "uCam"), ex, ey, ez);
        gl::Uniform1f(gl::GetUniformLocation(progMesh, "uNeon"), neon(t));
        gl::Uniform1f(gl::GetUniformLocation(progMesh, "uGlint"), -5.f + 10.f * clamp01((t - GLINT_T) / 0.7f) + (t < GLINT_T ? -20.f : 0.f) + (t > GLINT_T + 0.7f ? 20.f : 0.f));
        gl::Uniform1fv(gl::GetUniformLocation(progMesh, "uVis"), NGROUPS, vis); gl::Uniform1fv(gl::GetUniformLocation(progMesh, "uDraw"), NGROUPS, draw);
        gl::BindVertexArray(vao); gl::DrawElements(gl::TRIANGLES, RSP_NI, sizeof(RSP_IDX[0]) == 2 ? gl::UNSIGNED_SHORT : gl::UNSIGNED_INT, nullptr);
        if (!parts.empty()) {
            std::vector<float> buf; buf.reserve(parts.size() * 8);
            for (auto& p : parts) { if (buf.size() >= 4096 * 8) break; float a = clamp01(p.life / p.max); if (p.kind == 2) a = sinf(3.14159f * a);
                float k = p.kind == 2 ? 2.f : 0.f; buf.insert(buf.end(), {p.x, p.y, p.z, p.size * (p.kind == 2 ? 1 : (0.5f + 0.5f * a)), p.r * a * 3, p.g * a * 3, p.b * a * 3, k}); }
            gl::Enable(gl::BLEND); gl::BlendFunc(gl::ONE, gl::ONE); gl::DepthMask(0); gl::Enable(gl::PROGRAM_POINT_SIZE);
            gl::UseProgram(progPt); gl::UniformMatrix4fv(gl::GetUniformLocation(progPt, "uVP"), 1, 0, VP.m); gl::Uniform1f(gl::GetUniformLocation(progPt, "uPx"), (float)h * 1.9f);
            gl::BindVertexArray(ptVao); gl::BindBuffer(gl::ARRAY_BUFFER, ptVbo); gl::BufferSubData(gl::ARRAY_BUFFER, 0, buf.size() * sizeof(float), buf.data());
            gl::DrawArrays(gl::POINTS, 0, (gl::I)(buf.size() / 8)); gl::DepthMask(1); gl::Disable(gl::BLEND);
        }
        gl::Disable(gl::DEPTH_TEST);
        gl::BindFramebuffer(gl::READ_FRAMEBUFFER, msFbo); gl::BindFramebuffer(gl::DRAW_FRAMEBUFFER, sceneFbo);
        gl::BlitFramebuffer(0, 0, w, h, 0, 0, w, h, gl::COLOR_BUFFER_BIT, 0x2600 /*NEAREST*/);
        // bloom
        gl::BindVertexArray(fsVao); gl::ActiveTexture(gl::TEXTURE0);
        int qw = w / 4 > 1 ? w / 4 : 1, qh = h / 4 > 1 ? h / 4 : 1, ew = w / 8 > 1 ? w / 8 : 1, eh = h / 8 > 1 ? h / 8 : 1;
        gl::BindFramebuffer(gl::FRAMEBUFFER, bFbo[0]); gl::Viewport(0, 0, qw, qh); gl::UseProgram(progBright);
        gl::Uniform1i(gl::GetUniformLocation(progBright, "uT"), 0); gl::Uniform2f(gl::GetUniformLocation(progBright, "uTx"), 1.5f / w, 1.5f / h);
        gl::BindTexture(gl::TEXTURE_2D, sceneTex); gl::DrawArrays(gl::TRIANGLES, 0, 3);
        gl::UseProgram(progBlur); gl::Uniform1i(gl::GetUniformLocation(progBlur, "uT"), 0); gl::I uD = gl::GetUniformLocation(progBlur, "uD");
        auto blur = [&](int a, int b, int bw, int bh, float s) {
            gl::BindFramebuffer(gl::FRAMEBUFFER, bFbo[b]); gl::Viewport(0, 0, bw, bh); gl::BindTexture(gl::TEXTURE_2D, bTex[a]); gl::Uniform2f(uD, s / bw, 0); gl::DrawArrays(gl::TRIANGLES, 0, 3);
            gl::BindFramebuffer(gl::FRAMEBUFFER, bFbo[a]); gl::BindTexture(gl::TEXTURE_2D, bTex[b]); gl::Uniform2f(uD, 0, s / bh); gl::DrawArrays(gl::TRIANGLES, 0, 3); };
        blur(0, 1, qw, qh, 1.2f); blur(0, 1, qw, qh, 1.2f);
        gl::BindFramebuffer(gl::FRAMEBUFFER, bFbo[2]); gl::Viewport(0, 0, ew, eh); gl::BindTexture(gl::TEXTURE_2D, bTex[0]); gl::Uniform2f(uD, 0, 0); gl::DrawArrays(gl::TRIANGLES, 0, 3);
        blur(2, 3, ew, eh, 1.6f); blur(2, 3, ew, eh, 2.0f);
        // composite to the target
        gl::BindFramebuffer(gl::FRAMEBUFFER, target); gl::Viewport(0, 0, w, h); gl::UseProgram(progComp);
        gl::ActiveTexture(gl::TEXTURE0); gl::BindTexture(gl::TEXTURE_2D, sceneTex); gl::ActiveTexture(gl::TEXTURE0 + 1); gl::BindTexture(gl::TEXTURE_2D, bTex[0]);
        gl::ActiveTexture(gl::TEXTURE0 + 2); gl::BindTexture(gl::TEXTURE_2D, bTex[2]);
        gl::Uniform1i(gl::GetUniformLocation(progComp, "uS"), 0); gl::Uniform1i(gl::GetUniformLocation(progComp, "uB1"), 1); gl::Uniform1i(gl::GetUniformLocation(progComp, "uB2"), 2);
        float fl = t >= T_IGNITE ? 0.55f * expf(-(t - T_IGNITE) * 16.f) : 0.f;
        gl::Uniform1f(gl::GetUniformLocation(progComp, "uFlash"), fl);
        gl::Uniform1f(gl::GetUniformLocation(progComp, "uAb"), t >= T_IGNITE ? 0.012f * expf(-(t - T_IGNITE) * 8.f) : 0.f);
        gl::Uniform1f(gl::GetUniformLocation(progComp, "uFade"), fadeMul * smooth(t / 0.25f) * (1 - smooth((t - FADE_T) / (DURATION - FADE_T))));
        gl::DrawArrays(gl::TRIANGLES, 0, 3);
        gl::ActiveTexture(gl::TEXTURE0); gl::BindTexture(gl::TEXTURE_2D, 0); gl::BindVertexArray(0); gl::UseProgram(0);
    }
};

struct SplashOptions { bool skippable = true; bool sound = true; float volume = 1.0f; };

// Plays the whole intro on `win` (its GL 3.3 context must be current). Returns false if the player asked to quit.
static bool playSplash(SDL_Window* win, const SplashOptions& opt = SplashOptions()) {
    const char* env = getenv("ROSENAU_SPLASH"); if (env && env[0] == '0') return true;
    Splash* s = new Splash();
    if (!s->init(opt.sound)) { fprintf(stderr, "rosenau splash: GL setup failed, skipping\n"); delete s; return true; }
    // save the bits of GL state we change
    gl::I prevFbo = 0, prevProg = 0, prevVao = 0, prevVp[4] = {}; gl::GetIntegerv(gl::FRAMEBUFFER_BINDING, &prevFbo); gl::GetIntegerv(gl::CURRENT_PROGRAM, &prevProg);
    gl::GetIntegerv(gl::VERTEX_ARRAY_BINDING, &prevVao); gl::GetIntegerv(gl::VIEWPORT, prevVp);
    bool depth = gl::IsEnabled(gl::DEPTH_TEST), blend = gl::IsEnabled(gl::BLEND), cull = gl::IsEnabled(gl::CULL_FACE);
    SDL_AudioDeviceID dev = 0;
    if (opt.sound) {
        if (!SDL_WasInit(SDL_INIT_AUDIO)) SDL_InitSubSystem(SDL_INIT_AUDIO);
        SDL_AudioSpec want{}, have{}; want.freq = Synth::SR; want.format = AUDIO_F32SYS; want.channels = 2; want.samples = 1024;
        dev = SDL_OpenAudioDevice(nullptr, 0, &want, &have, 0);
        if (dev) { std::vector<float> il(s->snd.L.size() * 2); for (size_t i = 0; i < s->snd.L.size(); i++) { il[i * 2] = s->snd.L[i] * opt.volume; il[i * 2 + 1] = s->snd.R[i] * opt.volume; }
            SDL_QueueAudio(dev, il.data(), (Uint32)(il.size() * sizeof(float))); }
        else fprintf(stderr, "rosenau splash: no audio device (%s)\n", SDL_GetError());
    }
    bool quit = false; float skipAt = -1;
    std::vector<SDL_Event> keep;
    Uint64 t0 = SDL_GetPerformanceCounter(); double freq = (double)SDL_GetPerformanceFrequency();
    if (dev) SDL_PauseAudioDevice(dev, 0);
    for (;;) {
        float t = (float)((SDL_GetPerformanceCounter() - t0) / freq);
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) { quit = true; SDL_PushEvent(&e); break; }
            if (e.type == SDL_WINDOWEVENT) { keep.push_back(e); continue; }   // the game still needs these (fullscreen size changes)
            bool press = e.type == SDL_KEYDOWN || e.type == SDL_MOUSEBUTTONDOWN || e.type == SDL_CONTROLLERBUTTONDOWN || e.type == SDL_JOYBUTTONDOWN || e.type == SDL_FINGERDOWN;
            if (press && opt.skippable && t > 0.3f && skipAt < 0) skipAt = t;
        }
        if (quit) break;
        if (skipAt >= 0 && t - skipAt > 0.3f) break;
        if (t >= DURATION) break;
        int w = 0, h = 0; SDL_GL_GetDrawableSize(win, &w, &h);
        if (skipAt >= 0) { s->fadeMul = 1 - clamp01((t - skipAt) / 0.3f); if (dev) SDL_ClearQueuedAudio(dev); }
        s->render(t, w, h, 0);
        SDL_GL_SwapWindow(win);
    }
    if (dev) { SDL_CloseAudioDevice(dev); }
    s->shutdown(); delete s;
    gl::BindFramebuffer(gl::FRAMEBUFFER, (gl::U)prevFbo); gl::UseProgram((gl::U)prevProg); gl::BindVertexArray((gl::U)prevVao); gl::Viewport(prevVp[0], prevVp[1], prevVp[2], prevVp[3]);
    if (depth) gl::Enable(gl::DEPTH_TEST); else gl::Disable(gl::DEPTH_TEST); if (blend) gl::Enable(gl::BLEND); else gl::Disable(gl::BLEND);
    if (cull) gl::Enable(gl::CULL_FACE); else gl::Disable(gl::CULL_FACE); gl::DepthMask(1);
    gl::ClearColor(0, 0, 0, 1); gl::Clear(gl::COLOR_BUFFER_BIT); SDL_GL_SwapWindow(win);
    // hand the window events back to the game, plus a size event with the size the window has now, so a game that read
    // its drawable size before the splash (while fullscreen was still settling) resizes to the real one
    for (auto& e : keep) SDL_PushEvent(&e);
    { SDL_Event e{}; e.type = SDL_WINDOWEVENT; e.window.event = SDL_WINDOWEVENT_SIZE_CHANGED; e.window.windowID = SDL_GetWindowID(win);
      SDL_GetWindowSize(win, &e.window.data1, &e.window.data2); SDL_PushEvent(&e); }
    return !quit;
}

} // namespace rosenau
