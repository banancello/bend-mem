#version 330 core
in vec4 instance_color;
out vec4 fragment_color;
void main() {
    fragment_color = instance_color;
}
