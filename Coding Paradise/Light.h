class Light
{
protected:
bool shadow;
bool ambient;

float intensity;
float colour;

glm::vec3 position;
};

class PointLight: public Light
{
float range;
};

class SpotLight: public Light
{
float range;
float radius;
glm::vec3 angle;
}

class OmniLight: public Light
{
glm::vec3 rotation;
}