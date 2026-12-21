#version 330 core
layout(location = 0) in vec2 vertex_position;
layout(location = 1) in vec4 instance_data;
out vec4 instance_color;
void main() {
    vec2 p = vertex_position * 0.008 + instance_data.xy;
    gl_Position = vec4(p, instance_data.z, 1.0);
    instance_color = vec4(instance_data.w, 0.35, 1.0 - instance_data.w, 1.0);
}
