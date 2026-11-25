#version 330

// Input
in vec3 world_position;
in vec3 world_normal;

// Uniforms for light properties
uniform vec3 light_direction[2];
uniform vec3 light_position[2];
uniform vec3 eye_position;

uniform float material_kd;
uniform float material_ks;
uniform int material_shininess;

// TODO(student): Declare any other uniforms

uniform vec3 object_color;
uniform int is_spotlight;
uniform float cut_off;

// Output
layout(location = 0) out vec4 out_color;

float computeLight(vec3 light_pos, vec3 light_dir){
    vec3 N = normalize(world_normal);
    vec3 L = normalize(light_pos - world_position);
    vec3 V = normalize(eye_position - world_position);
    vec3 R = reflect(-L, N); // Phong

    // TODO(student): Define ambient, diffuse and specular light components
    float diffuse_light = material_kd * max(dot(N, L), 0.0);
    float specular_light = 0.0;

    if (diffuse_light > 0)
    {
        specular_light = material_ks * pow(max(dot(V, R), 0.0), float(material_shininess));
    }

    // TODO(student): If (and only if) the light is a spotlight, we need to do
    // some additional things.
    float light_att_factor;
    float d = distance(light_pos, world_position);
    if(is_spotlight == 1){
        float cut_off = radians(30.0f);
        float spot_light = dot(-L, normalize(light_dir));
        float spot_light_limit = cos(cut_off);
        if (spot_light <= spot_light_limit)
            return 0.0;
        float linear_att = (spot_light - spot_light_limit) / (1.0f - spot_light_limit);
        light_att_factor = pow(linear_att, 2.0f) * 1.0f / (d * d); 
    } 
    else{
        float d = distance(light_pos, world_position);
        light_att_factor = 1.0 / (d * d);
    }

    // TODO(student): Compute the total light. You can just add the components
    // together, but if you're feeling extra fancy, you can add individual
    // colors to the light components. To do that, pick some vec3 colors that
    // you like, and multiply them with the respective light components.
    return light_att_factor * (diffuse_light + specular_light);
}

void main()
{
    float light = 0.25f; // practic ambient_light de la inceput
    for(int i = 0; i < 2; i++){ // nr de lumini
        light += computeLight(light_position[i], light_direction[i]);
    }
    // TODO(student): Write pixel out color
    out_color = vec4(object_color * light, 1);

}
