#version 330 core

in vec2 vUV;
out vec4 FragColor;

uniform sampler2D uScene;
uniform float uAspect;
uniform float uTime;
uniform int uPhase;
uniform float uDistortion;
uniform float uEyeScale;
uniform float uEyeOpen;
uniform float uIrisRadius;

float hash1(float v)
{
    return fract(sin(v * 127.1) * 43758.5453123);
}

float ease(float t)
{
    t = clamp(t, 0.0, 1.0);
    return t * t * (3.0 - 2.0 * t);
}

vec3 glitchedScene(vec2 uv, float amount)
{
    float band = floor(uv.y * 72.0 + uTime * 16.0);
    float flicker = hash1(band + floor(uTime * 19.0));
    float rowShift = (flicker - 0.5) * 0.12 * amount;
    rowShift *= step(0.62, flicker);

    float wobble = sin(uv.y * 110.0 + uTime * 20.0) * 0.003 * amount;
    vec2 sampleUV = clamp(uv + vec2(rowShift + wobble, 0.0), 0.001, 0.999);

    float split = 0.008 * amount;
    float r = texture(uScene, clamp(sampleUV + vec2(split, 0.0), 0.001, 0.999)).r;
    float g = texture(uScene, sampleUV).g;
    float b = texture(uScene, clamp(sampleUV - vec2(split, 0.0), 0.001, 0.999)).b;

    vec3 scene = vec3(r, g, b);

    float scan = 0.90 + 0.10 * sin(uv.y * 900.0);
    float darkBar = step(0.91, hash1(floor(uv.y * 50.0 + uTime * 7.0)));
    scene *= mix(1.0, scan * (1.0 - darkBar * 0.55), amount);

    float noise = hash1(dot(floor(uv * vec2(600.0, 380.0)), vec2(1.7, 4.3)) + uTime * 100.0);
    scene += (noise - 0.5) * 0.12 * amount;

    return max(scene, vec3(0.0));
}

float lineSegment(vec2 p, vec2 a, vec2 b, float thickness)
{
    vec2 pa = p - a;
    vec2 ba = b - a;
    float h = clamp(dot(pa, ba) / dot(ba, ba), 0.0, 1.0);
    float d = length(pa - ba * h);
    return 1.0 - smoothstep(thickness, thickness + 0.0035, d);
}

float circleLine(vec2 p, float radius, float thickness)
{
    float d = abs(length(p) - radius);
    return 1.0 - smoothstep(thickness, thickness + 0.0035, d);
}

float arcLine(vec2 p, float radius, float thickness, float minAngle, float maxAngle)
{
    float ang = atan(p.y, p.x);
    float c = circleLine(p, radius, thickness);
    float m = step(minAngle, ang) * step(ang, maxAngle);
    return c * m;
}

float occultAroundEye(vec2 q)
{
    float g = 0.0;

    vec2 top = q - vec2(0.0, 0.34);
    g = max(g, circleLine(top, 0.05, 0.0045));
    g = max(g, lineSegment(top, vec2(-0.09, 0.0), vec2(0.09, 0.0), 0.0045));
    g = max(g, lineSegment(top, vec2(0.0, -0.08), vec2(0.0, 0.08), 0.0040));
    g = max(g, lineSegment(top, vec2(-0.055, -0.055), vec2(0.055, 0.055), 0.0038));
    g = max(g, lineSegment(top, vec2(0.055, -0.055), vec2(-0.055, 0.055), 0.0038));

    vec2 bot = q - vec2(0.0, -0.33);
    g = max(g, arcLine(bot, 0.06, 0.0040, 0.15, 2.99));
    g = max(g, lineSegment(bot, vec2(-0.09, -0.015), vec2(0.09, -0.015), 0.0042));
    g = max(g, lineSegment(bot, vec2(-0.06, 0.05), vec2(0.0, -0.08), 0.0038));
    g = max(g, lineSegment(bot, vec2(0.06, 0.05), vec2(0.0, -0.08), 0.0038));

    vec2 left = q - vec2(-0.58, 0.0);
    g = max(g, circleLine(left, 0.045, 0.0042));
    g = max(g, lineSegment(left, vec2(0.0, -0.09), vec2(0.0, 0.09), 0.0040));
    g = max(g, lineSegment(left, vec2(-0.07, -0.05), vec2(0.07, 0.05), 0.0038));
    g = max(g, lineSegment(left, vec2(-0.07, 0.05), vec2(0.07, -0.05), 0.0038));

    vec2 right = q - vec2(0.58, 0.0);
    g = max(g, arcLine(right, 0.05, 0.0040, -1.8, 1.8));
    g = max(g, lineSegment(right, vec2(-0.085, 0.0), vec2(0.085, 0.0), 0.0042));
    g = max(g, lineSegment(right, vec2(-0.05, -0.06), vec2(0.05, 0.06), 0.0038));
    g = max(g, lineSegment(right, vec2(-0.05, 0.06), vec2(0.05, -0.06), 0.0038));

    vec2 ul = q - vec2(-0.34, 0.23);
    g = max(g, lineSegment(ul, vec2(-0.06, 0.0), vec2(0.06, 0.0), 0.0035));
    g = max(g, lineSegment(ul, vec2(0.0, -0.06), vec2(0.0, 0.06), 0.0035));

    vec2 ur = q - vec2(0.34, 0.23);
    g = max(g, lineSegment(ur, vec2(-0.05, -0.05), vec2(0.05, 0.05), 0.0035));
    g = max(g, lineSegment(ur, vec2(-0.05, 0.05), vec2(0.05, -0.05), 0.0035));

    vec2 dl = q - vec2(-0.34, -0.22);
    g = max(g, circleLine(dl, 0.032, 0.0035));
    g = max(g, lineSegment(dl, vec2(0.0, -0.05), vec2(0.0, 0.05), 0.0032));

    vec2 dr = q - vec2(0.34, -0.22);
    g = max(g, arcLine(dr, 0.04, 0.0035, 0.0, 3.14));
    g = max(g, lineSegment(dr, vec2(-0.05, -0.02), vec2(0.05, -0.02), 0.0032));

    return clamp(g, 0.0, 1.0);
}

void main()
{
    vec2 p = (vUV - 0.5) * vec2(uAspect, 1.0);
    vec3 scene = texture(uScene, vUV).rgb;

    if (uPhase == 1)
    {
        float a = ease(uDistortion);
        vec3 damaged = glitchedScene(vUV, a);

        damaged *= 1.0 - ease(clamp((a - 0.72) / 0.28, 0.0, 1.0));

        FragColor = vec4(damaged, 1.0);
        return;
    }

    float scale = max(uEyeScale, 0.001);
    float openAmount = (uPhase == 2) ? 0.0 : ease(uEyeOpen);
    float rad = max(uIrisRadius, 0.0);

    float eyeVisibility = 1.0;
    if (uPhase == 4)
    {
        eyeVisibility = 1.0 - ease(clamp((rad - 0.20) / 0.44, 0.0, 1.0));
    }

    float halfW = 0.42 * scale;
    float x = p.x / max(halfW, 0.001);
    float profile = pow(max(0.0, 1.0 - x * x), 0.72);

    float upper = 0.16 * scale * profile * openAmount;
    float lower = -0.125 * scale * profile * openAmount;
    float aa = 0.0035;

    float insideWidth = 1.0 - smoothstep(0.94, 1.0, abs(x));

    float insideLids = 0.0;
    if (uPhase != 2)
    {
        insideLids = smoothstep(lower - aa, lower + aa, p.y) * (1.0 - smoothstep(upper - aa, upper + aa, p.y));
    }

    float eyeMask = insideWidth * insideLids;

    vec3 color = vec3(0.0);

    if (uPhase == 2)
    {
        float closedY = -0.021 * scale * (1.0 - x * x);

        float mainLine = exp(-pow((p.y - closedY) / (0.0048 + 0.001 * scale), 2.0)) * insideWidth;
        float secondLine = exp(-pow((p.y - (closedY + 0.018 * scale)) / 0.0065, 2.0)) * insideWidth * 0.22;

        color += mainLine * vec3(0.72, 0.05, 0.06);
        color += secondLine * vec3(0.22, 0.015, 0.02);

        FragColor = vec4(clamp(color, 0.0, 1.0), 1.0);
        return;
    }

    color = vec3(0.0);

    float pupil = 1.0 - smoothstep(rad - 0.004, rad + 0.004, length(p));
    float aperture = pupil * eyeMask;

    if (uPhase == 4)
    {
        float release = ease(clamp((rad - 0.14) / 0.28, 0.0, 1.0));
        aperture = mix(aperture, pupil, release);
    }

    vec2 q = p / max(scale, 0.001);
    float glyphs = occultAroundEye(q);
    glyphs *= eyeVisibility * (0.35 + 0.65 * openAmount);

    color += glyphs * vec3(0.60, 0.03, 0.04);
    color = mix(color, scene, clamp(aperture, 0.0, 1.0));

    float edgeTop = exp(-pow((p.y - upper) / 0.0045, 2.0));
    float edgeBot = exp(-pow((p.y - lower) / 0.0045, 2.0));
    float outline = max(edgeTop, edgeBot) * insideWidth;

    color = mix(color, vec3(0.72, 0.05, 0.06), clamp(outline * 0.85 * eyeVisibility, 0.0, 0.85));

    float irisRing = exp(-pow((length(p) - rad) / 0.006, 2.0)) * eyeMask;
    color += irisRing * vec3(0.52, 0.03, 0.04) * eyeVisibility;

    FragColor = vec4(clamp(color, 0.0, 1.0), 1.0);
}
