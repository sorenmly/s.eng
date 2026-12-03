#version 330 core
out vec4 FragColor;

in vec3 ourCol;
in vec2 TexCoord;

uniform sampler2D ourTexture;
void main()
{
  FragColor = texture(ourTexture, TexCoord) * vec4(ourCol, 1.0f);
}
