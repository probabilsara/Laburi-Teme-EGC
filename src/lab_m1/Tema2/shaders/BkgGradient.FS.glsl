#version 330

in vec3 world_direction;

layout(location = 0) out vec4 out_color;

void main(){
    float height = normalize(world_direction).y * 0.5 + 0.5;

    // A7: combina culorile in functie de directia verticala globala
    vec3 lowerColor = vec3(14.0, 8.0, 24.0) / 255.0;
    vec3 upperColor = vec3(44.0, 17.0, 79.0) / 255.0;
    vec3 color = mix(lowerColor, upperColor, height);

    out_color = vec4(color, 1.0);
}
