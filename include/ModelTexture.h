#pragma once

class ModelTexture {

    public:
        ModelTexture(unsigned int textureID);

        unsigned int getID();
        void changeID(unsigned int textureID);
        bool IsUseFakeLighting();
        void setUseFakeLighting(bool useFakeLighting);

    private:
        unsigned int textureID;
        bool useFakeLighting = false;
};