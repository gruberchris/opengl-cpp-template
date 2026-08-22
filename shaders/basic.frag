#version 460 core

in vec3 vertexColor;
in vec2 texCoord;

out vec4 FragColor;

void main() {
    // Use the vertex color directly (assigned per-face in Mesh::CreateCube)
    FragColor = vec4(vertexColor, 1.0);
}
