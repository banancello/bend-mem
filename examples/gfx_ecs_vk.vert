#version 450
layout(location = 0) in vec4 instance_data;
layout(location = 0) out vec4 instance_color;
void main() {
    const vec2 vertices[3] = vec2[3](
        vec2(-0.7, -0.6),
        vec2( 0.7, -0.6),
        vec2( 0.0,  0.8)
    );
    float gx = float(gl_InstanceIndex % 200) * 0.0095 - 0.95;
    float gy = float(gl_InstanceIndex / 200) * 0.0095 - 0.45;
    vec2 p = vertices[gl_VertexIndex] * 0.004 + instance_data.xy + vec2(gx, gy);
    gl_Position = vec4(p, instance_data.z, 1.0);
    instance_color = vec4(instance_data.w, 0.35, 1.0 - instance_data.w, 1.0);
}
