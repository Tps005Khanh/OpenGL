#version 330 core
out vec4 FragColor;  
in vec4 vertexColor;
uniform float uniColor;

void main()
{
    FragColor = vec4(vertexColor.x*uniColor, vertexColor.y*uniColor, vertexColor.z*uniColor ,1.0f);
}