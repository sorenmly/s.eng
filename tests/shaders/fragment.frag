#version 330 core
out vec4 FragColor;

uniform vec3 col;

void main()
{
  FragColor = vec4(col.x, col.y, col.z, 1.0f);
}
