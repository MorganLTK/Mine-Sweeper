
#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

out vec4 finalColor;

uniform sampler2D texture0;
uniform vec2 resolution;
uniform float time;

// Random noise generator
float hash(vec2 p)
{
    return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453);
}

void main()
{
    vec2 uv = fragTexCoord;

 
    //screen curving
   

    vec2 centered = uv * 2.0 - 1.0;

    float radius = dot(centered, centered);

    uv = centered * (1.0 + radius * 0.018);
    uv = uv * 0.5 + 0.5;

    //glitch effect

    float row = floor(uv.y * resolution.y / 3.0);

    float glitch = hash(vec2(row, floor(time * 4.0)));

    if (glitch > 0.997)
    {
        uv.x += 2.0 / resolution.x;
    }

    //RGB separation 
    vec3 color = texture(texture0, uv).rgb;

    
    // colour grading
    

    color *= vec3(1.1, 1.3, 1.4);

    
    // scanlines
    

    float scanline = sin(uv.y * resolution.y * 3.14159);

    color *= 0.94 + scanline * 0.035;

  
    // glow
  

    vec2 pixel = 1.0 / resolution;

    vec3 blur =
        texture(texture0, uv + vec2(pixel.x, 0.0)).rgb +
        texture(texture0, uv - vec2(pixel.x, 0.0)).rgb +
        texture(texture0, uv + vec2(0.0, pixel.y)).rgb +
        texture(texture0, uv - vec2(0.0, pixel.y)).rgb;

    blur *= 0.25;

    vec3 glow = max(blur - 0.55, 0.0);

    color += glow * 0.22;

    
    //vignette
    

    vec2 vignetteUV = fragTexCoord * (1.0 - fragTexCoord);

    float vignette = vignetteUV.x * vignetteUV.y * 16.0;

    vignette = clamp(pow(vignette, 0.25), 0.0, 1.0);

    color *= vignette;

   
    //digital noise
   

    float noise = hash(
        gl_FragCoord.xy + floor(time * 30.0)
    );

    color += (noise - 0.5) * 0.018;

   
    //screen edge mask
   

    float edge = min(
        min(uv.x, 1.0 - uv.x),
        min(uv.y, 1.0 - uv.y)
    );

    float mask = smoothstep(0.0, 0.025, edge);

    color *= mask;

    finalColor = vec4(color, 1.0) * fragColor;
}
