#include "TexturedModel.h"

TexturedModel::TexturedModel(RawModel& rawModel, ModelTexture& diffMap, ModelTexture& specMap, ModelTexture& normalMap, float shininess)
    :rawModel(rawModel), diffuse(diffMap), specular(specMap), normal(normalMap) {
        this->shininess = shininess;
    }

RawModel& TexturedModel::getRawModel() {
    return this->rawModel;
}

ModelTexture& TexturedModel::getDiffMap() {
    return this->diffuse;
}
ModelTexture& TexturedModel::getSpecMap() {
    return this->specular;
}
ModelTexture& TexturedModel::getNormalMap() {
    return this->normal;
}
float TexturedModel::getShininess(){
    return this->shininess;
}