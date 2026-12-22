#version 450
layout(location = 0) in vec4 instance_color;
layout(location = 0) out vec4 fragment_color;
void main() {
    fragment_color = instance_color;
}
