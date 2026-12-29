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

float hash3(vec3 p){
    return fract(sin(dot(p, vec3(127.1, 311.7, 74.7))) * 43758.5453);
}

vec3 gradientAt(vec3 latticePoint){
    float angle = hash3(latticePoint) * 6.2831853;
    float z = hash3(latticePoint + vec3(19.19, 7.23, 31.71)) * 2.0 - 1.0;
    float radial = sqrt(max(1.0 - z * z, 0.0));
    return vec3(radial * cos(angle), radial * sin(angle), z);
}

float perlinNoise(vec3 p){
    vec3 cell = floor(p);
    vec3 local = fract(p);
    vec3 fade = local * local * local * (local * (local * 6.0 - 15.0) + 10.0);

    float n000 = dot(gradientAt(cell + vec3(0.0, 0.0, 0.0)), local - vec3(0.0, 0.0, 0.0));
    float n100 = dot(gradientAt(cell + vec3(1.0, 0.0, 0.0)), local - vec3(1.0, 0.0, 0.0));
    float n010 = dot(gradientAt(cell + vec3(0.0, 1.0, 0.0)), local - vec3(0.0, 1.0, 0.0));
    float n110 = dot(gradientAt(cell + vec3(1.0, 1.0, 0.0)), local - vec3(1.0, 1.0, 0.0));
    float n001 = dot(gradientAt(cell + vec3(0.0, 0.0, 1.0)), local - vec3(0.0, 0.0, 1.0));
    float n101 = dot(gradientAt(cell + vec3(1.0, 0.0, 1.0)), local - vec3(1.0, 0.0, 1.0));
    float n011 = dot(gradientAt(cell + vec3(0.0, 1.0, 1.0)), local - vec3(0.0, 1.0, 1.0));
    float n111 = dot(gradientAt(cell + vec3(1.0, 1.0, 1.0)), local - vec3(1.0, 1.0, 1.0));

    float lower = mix(mix(n000, n100, fade.x), mix(n010, n110, fade.x), fade.y);
    float upper = mix(mix(n001, n101, fade.x), mix(n011, n111, fade.x), fade.y);
    return clamp(mix(lower, upper, fade.z) * 1.5, -1.0, 1.0);
}

void main(){
    float noiseValue = perlinNoise(v_position * deformationFrequency + deformationOffset);
    float displacement = noiseValue * deformationAmplitude;
    vec3 deformedPosition = v_position + normalize(v_normal) * displacement;

    frag_color = v_color;
    gl_Position = Projection * View * Model * vec4(deformedPosition, 1.0);
}
