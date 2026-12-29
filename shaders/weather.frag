#version 440
layout(location = 0) in vec2 qt_TexCoord0;
layout(location = 0) out vec4 fragColor;
layout(std140, binding = 0) uniform buf {
    mat4 qt_Matrix;
    float qt_Opacity;
    float phase;
    float aspect;
    float night;
    int mode;
};

// Cell-local noise keeps the number of operations independent of particle count.
float hash21(vec2 p)
{
    vec3 q = fract(p.xyx * vec3(.1031, .1030, .0973));
    q += dot(q, q.yzx + 33.33);
    return fract((q.x + q.y) * q.z);
}

float noise2(vec2 p)
{
    vec2 cell = floor(p);
    vec2 f = fract(p);
    f = f*f*(3.0-2.0*f);
    return mix(mix(hash21(cell), hash21(cell+vec2(1,0)), f.x),
               mix(hash21(cell+vec2(0,1)), hash21(cell+1.0), f.x), f.y);
}

float ridge(float x, float seed)
{
    return .49*sin(x*3.3+seed) + .23*sin(x*8.1+seed*.27)
        + .16*sin(x*17.7+seed) + .08*sin(x*41.0+seed*.67) + .04*sin(x*82.3+seed);
}

float precipitation(vec2 p, float t, bool snow)
{
    vec2 grid = snow ? vec2(45.0,39.0) : vec2(68.0, 9.0);
    p.x += snow ? .008*sin(p.y*7.0+t) : .16*p.y;
    p.y -= t*(snow ? .029 : .32);
    vec2 id = floor(p*grid);
    vec2 d = fract(p*grid)-.5;
    float h = hash21(id);
    d.x -= .77*(h-.5);
    d.y -= .33*(fract(h*61.0)-.5);
    d.y *= snow ? 1.15 : .11;
    return (1.0-smoothstep(.014, snow ? .082 : .048,length(d))) * h;
}

void main()
{
    vec2 uv = qt_TexCoord0;
    vec2 p = vec2(uv.x*aspect, uv.y);
    // A circular path makes the minute-long animation loop continuous.
    vec2 drift = vec2(sin(phase), cos(phase))*.18;
    float storm = float(mode == 2 || mode == 6);
    float haze = float(mode == 5);
    float cover = mode == 0 ? .12 : (mode == 1 ? .78 : .57);
    vec3 zenith = mix(vec3(.14,.22,.29),vec3(.051,.080,.14),night);
    vec3 horizon = mix(vec3(.82,.54,.40),vec3(.25,.29,.36),night);
    horizon = mix(horizon,vec3(.35,.43,.47)*(1.0-.45*night),max(storm*.77,haze*.74));
    vec3 sky = mix(zenith,horizon,smoothstep(.0,.79,uv.y));
    vec2 lightDelta = (uv-vec2(.76,.385))*vec2(aspect,1.0);
    float radius = length(lightDelta);
    vec3 light = mix(vec3(1.0,.80,.56),vec3(.81,.85,.84),night);
    float visibility = (1.0-storm*.80)*(1.0-haze*.69);
    sky += light*exp(-radius*8.0)*.27*visibility;
    sky = mix(sky,light, (1.0-smoothstep(.036,.038,radius))*visibility*.94);
    vec2 field = p*vec2(2.1,9.3)+drift;
    float cloud = .64*noise2(field)+.26*noise2(field*2.4)+.10*noise2(field*5.0);
    sky = mix(sky,zenith*.84,smoothstep(.36,.72,cloud)*cover*(1.0-.44*uv.y));
    // Back-to-front ridgelines split the horizon into three atmospheric depths.
    for (int layer = 0; layer < 3; ++layer) {
        float i = float(layer);
        float line = .64+i*.106 + (.053+i*.013)*ridge(p.x+i*.31,8.0+3.0*i);
        vec3 rock = mix(horizon*.67,zenith*.42,.28+i*.33);
        sky = mix(sky,rock,smoothstep(line-.0015,line+.0015,uv.y));
    }
    if (mode == 5 || mode == 4) {
        float band = noise2(p*vec2(2.2,23.0)+drift*2.0);
        sky = mix(sky, horizon, smoothstep(.30,.85,band)*(mode==5 ? .35 : .12));
    }
    if (mode == 2 || mode == 3 || mode == 6) {
        // Crossfade periodic particle streams to keep a seamless loop.
        float a = phase/6.2831853;
        float fall = mix(precipitation(p,60.0*a,mode==3),
                         precipitation(p,60.0*(a-1.0),mode==3),smoothstep(.70,1.0,a));
        sky = mix(sky,light,fall*(mode==3 ? .75 : .33));
    }
    if (mode == 6)
        sky += .018*(.5+.5*sin(phase*2.0))*exp(-radius*6.0);
    // Local shading preserves text contrast and leaves the distant light open.
    sky *= 1.0-.47*(1.0-smoothstep(.0,.85,uv.x));
    sky *= 1.0-.22*smoothstep(.80,1.0,uv.y);
    fragColor = vec4(sky,1.0)*qt_Opacity;
}
