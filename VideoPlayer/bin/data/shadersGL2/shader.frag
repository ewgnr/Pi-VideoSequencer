OF_GLSL_SHADER_HEADER

uniform sampler2D tex0;
uniform vec2 resolution;
uniform float alpha;

varying vec2 varyingTexCoord;

void main()
{
    gl_FragColor = texture2D(tex0, vec2(resolution.x - varyingTexCoord.x, resolution.y - varyingTexCoord.y) / resolution);
    gl_FragColor *= alpha;
}
