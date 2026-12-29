#version 330

in vec2 screen_position;

uniform mat4 View;
uniform mat4 Projection;

layout(location = 0) out vec4 out_color;

void main(){
    // reconstruieste raza vizuala si o roteste in spatiul global pentru a pastra orientarea gradientului
    vec4 viewDirection = inverse(Projection) * vec4(screen_position, -1.0, 1.0);
    vec3 worldDirection = normalize(mat3(transpose(View)) * normalize(viewDirection.xyz / viewDirection.w));
    float height = worldDirection.y * 0.5 + 0.5;

    // A7: combina culorile in functie de directia verticala globala
    vec3 lowerColor = vec3(14,8,24) / 255.0;
    vec3 upperColor = vec3(44,17,79) / 255.0;
    vec3 color = mix(lowerColor, upperColor, height);

    out_color = vec4(color, 1.0);
}
