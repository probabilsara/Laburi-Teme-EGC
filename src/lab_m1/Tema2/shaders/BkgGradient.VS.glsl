#version 330

// A7: patrulaterul este deja in spatiul clip, deci nu se aplica matricele camerei
layout(location = 0) in vec3 v_position;

out vec2 screen_position;

void main(){
    screen_position = v_position.xy;
    gl_Position = vec4(v_position.xy, 0.0, 1.0);
}
