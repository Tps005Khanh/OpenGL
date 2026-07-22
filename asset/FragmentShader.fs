#version 330 core
out vec4 FragColor;  
in vec4 vertexColor;
uniform float uniColor;

void main()
{
    FragColor = vec4(0.0, uniColor, 0.0, vertexColor.z);
}