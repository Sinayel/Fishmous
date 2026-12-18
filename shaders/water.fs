#version 330

// Water shader for the pond: gentle pixel-art ripples + moving light glints.
// Only applied where the mask is white (open water), the rest of the background stays still.

in vec2 fragTexCoord;           // Pixel position in the texture (0.0 -> 1.0), given by raylib
in vec4 fragColor;              // Tint color passed to DrawTexture

uniform sampler2D texture0;     // The background being drawn
uniform sampler2D mask;         // Water mask: white = water, black = ground / dock
uniform vec4 colDiffuse;        // Given by raylib
uniform float time;             // Seconds since the game started (sent from the C code)

out vec4 finalColor;

// Resolution of the pixel-art drawing (background4 = 640x360 shown x2)
const vec2 RES = vec2(640.0, 360.0);

void main()
{
    // Work on whole art pixels so the pixel-art stays sharp
    vec2 pix = floor(fragTexCoord * RES);
    float water = texture(mask, fragTexCoord).r;

    // Ripple: each row slides left/right, by 0 or 1 art pixel
    float wave = sin(pix.y * 0.35 + time * 1.8)
               + 0.5 * sin(pix.y * 0.9 - time * 2.6 + pix.x * 0.05);
    float offset = floor(wave * 0.75 * water + 0.5);
    vec2 uv = (pix + vec2(offset, 0.0) + 0.5) / RES;

    // Never pull ground or dock pixels into the water
    if (texture(mask, uv).r < 0.5)
        uv = (pix + 0.5) / RES;

    vec4 color = texture(texture0, uv);

    // Light glints: short dashes that twinkle at random places on the surface
    vec2 cell = floor(pix / vec2(8.0, 4.0));                    // the water is cut in 8x4 cells
    float cycle = floor(time * 0.8 + cell.x * 0.37);            // each cell changes at its own rhythm
    float rnd = fract(sin(dot(cell + cycle * vec2(3.1, 1.7), vec2(12.9898, 78.233))) * 43758.5453);
    float fade = sin(fract(time * 0.8 + cell.x * 0.37) * 3.14159); // appear then disappear smoothly
    vec2 in_cell = mod(pix, vec2(8.0, 4.0));
    float dash = step(2.0, in_cell.x) * step(in_cell.x, 5.0) * step(1.0, in_cell.y) * step(in_cell.y, 1.0);
    color.rgb += step(0.95, rnd) * dash * fade * 0.22 * water;

    finalColor = color * colDiffuse * fragColor;
}
