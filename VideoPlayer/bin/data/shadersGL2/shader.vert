OF_GLSL_SHADER_HEADER

varying vec2 varyingTexCoord;

void main()
{
    varyingTexCoord = gl_MultiTexCoord0.xy;

    // send the vertices to the fragment shader
    gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
}
