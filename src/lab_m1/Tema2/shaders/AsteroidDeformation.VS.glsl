#version 330

layout(location = 0) in vec3 v_position;
layout(location = 1) in vec3 v_normal;
layout(location = 3) in vec3 v_color;

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;
uniform float deformationAmplitude;
uniform float deformationFrequency;
uniform vec3 deformationOffset;

out vec3 frag_color;

// A2: trei unde sinusoidale combina forme diferite
float proceduralShape(vec3 p){
    return (
        sin(dot(p, vec3(1.0, 2.0, 3.0))) +
        sin(dot(p, vec3(2.5, 0.5, 1.5))) +
        cos(dot(p, vec3(0.5, 3.0, 1.0)))
    ) / 3.0;
}

void main(){
    // deplaseaza varful pe normala folosind functia procedurala
    float shapeValue = proceduralShape(v_position * deformationFrequency + deformationOffset);
    float displacement = shapeValue * deformationAmplitude;
    vec3 deformedPosition = v_position + normalize(v_normal) * displacement;

    frag_color = v_color;
    gl_Position = Projection * View * Model * vec4(deformedPosition, 1.0);
}
