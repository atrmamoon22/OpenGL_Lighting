#pragma once
#include "RawModel.h"
#include "ModelTexture.h"

class TexturedModel {

    public:
        TexturedModel(RawModel& rawModel, ModelTexture& diffMap, ModelTexture& specMap, ModelTexture& normalMap, float shininess);

        RawModel& getRawModel();

        ModelTexture& getDiffMap();
        ModelTexture& getSpecMap();
        ModelTexture& getNormalMap();
        float getShininess();

    private:

        RawModel rawModel;

        ModelTexture diffuse;
        ModelTexture  specular;
        ModelTexture  normal;
        float shininess;
};