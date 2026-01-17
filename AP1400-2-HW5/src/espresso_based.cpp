#include "espresso_based.h"

void EspressoBased::brew(){

}

std::vector<Ingredient*>& EspressoBased::get_ingredients(){
    return this->ingredients;
}

EspressoBased::~EspressoBased(){
    for(auto i :this->ingredients){
        delete i;
    }
    ingredients.clear();
}

EspressoBased::EspressoBased(){
    this->ingredients.clear();
}

EspressoBased::EspressoBased(const EspressoBased& esp){
    for(auto i :esp.ingredients){
        this->ingredients.push_back(i);
    }
}

void EspressoBased::operator=(const EspressoBased& esp){
    for(auto i :esp.ingredients){
        this->ingredients.push_back(i);
    }
}
