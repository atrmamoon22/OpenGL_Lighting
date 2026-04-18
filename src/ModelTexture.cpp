#include "ModelTexture.h"

ModelTexture::ModelTexture(unsigned int textureID) {

    this->textureID = textureID;
}

bool ModelTexture::IsUseFakeLighting(){
    return this->useFakeLighting;
}
void ModelTexture::setUseFakeLighting(bool useFakeLighting){
    this->useFakeLighting = useFakeLighting;
}
unsigned int ModelTexture::getID() {
    return textureID;
}
void ModelTexture::changeID(unsigned int textureID){
    this->textureID = textureID;
}