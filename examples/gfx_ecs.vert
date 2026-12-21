#version 330 core
layout(location = 1) in vec4 instance_data;
out vec4 instance_color;
void main() {
    const vec2 vertices[3] = vec2[3](
        vec2(-0.7, -0.6),
        vec2( 0.7, -0.6),
        vec2( 0.0,  0.8)
    );
    float gx = float(gl_InstanceID % 200) * 0.0095 - 0.95;
    float gy = float(gl_InstanceID / 200) * 0.0095 - 0.45;
    vec2 p = vertices[gl_VertexID] * 0.004 + instance_data.xy + vec2(gx, gy);
    gl_Position = vec4(p, instance_data.z, 1.0);
    instance_color = vec4(instance_data.w, 0.35, 1.0 - instance_data.w, 1.0);
}
