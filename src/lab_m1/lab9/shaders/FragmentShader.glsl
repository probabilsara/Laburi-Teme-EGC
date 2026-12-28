#version 330

// Input
in vec2 texcoord;

// Uniform properties
uniform sampler2D texture_1;
uniform sampler2D texture_2;
// TODO(student): Declare various other uniforms
uniform int mix_textures;

// Output
layout(location = 0) out vec4 out_color;


void main()
{
    // TODO(student): Calculate the out_color using the texture2D() function.
	vec4 color1 = texture2D(texture_1, texcoord);
    
    if (mix_textures == 1){ // mixxx
        vec4 color2 = texture2D(texture_2, texcoord);
        out_color = mix(color1, color2, 0.2f); // ultimul parametru reprezinta factorul de interpolare intre cele 2 culori, avand valoare intre 0 si 1
    } 
    else{
        out_color = color1;
    }

    if(out_color.a < 0.5f){
        discard;
    }
}
