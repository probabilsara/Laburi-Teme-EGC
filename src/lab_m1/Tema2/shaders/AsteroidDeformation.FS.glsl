#version 330

in vec3 frag_color;

layout(location = 0) out vec4 out_color;

void main(){
    // A2 modifica geometria in vertex shader -- se pastreaza culoarea asteroidului
    out_color = vec4(frag_color, 1.0);
}
