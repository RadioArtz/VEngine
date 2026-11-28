#version 330 core
in vec3 Normal;
in vec2 TexCoord;
in vec3 FragPos;
out vec4 FragColor;

uniform float _time;
uniform vec3 _ambientColor;
uniform vec3 _viewPos;

uniform vec3 diffuseColor;

uniform vec3 diffuseLightColor;
uniform vec3 specularLightColor;
uniform float specularHardness;
uniform vec3 lightPosition;

struct PointLight
{
    vec3 Position;
    vec3 DiffuseColor;
    float SpecularIntensity;
    float SpecularHardness;
    float AttenuationRange;
};

void main()
{

    //ambient
    float ambientStrength = 1.0f;
    vec3 ambientLight = ambientStrength * _ambientColor;

    //diff
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPosition - FragPos);  

    float diffuseStrength = max(dot(norm, lightDir),0.0f);
    vec3 diffuseLight = diffuseStrength * diffuseLightColor;

    //spec
    vec3 viewDir = normalize(_viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);  

    float spec = pow(max(dot(viewDir, reflectDir), 0.0f), specularHardness);
    vec3 specularLight = spec * specularLightColor;

    //final
    vec3 lightResult = ambientLight + diffuseLight + specularLight;

    vec3 result = lightResult * diffuseColor  * vec3(0.05f);

    FragColor = vec4(result,1.0f);
}

vec3 CalculatePointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewPos)
{
    vec3 lightDir = normalize(light.Position - FragPos);  
    float diff = max(dot(normal, lightDir),0.0f);
    vec3 viewDir = normalize(_viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0f), light.SpecularHardness);
    
    return vec3(0.0f);
}