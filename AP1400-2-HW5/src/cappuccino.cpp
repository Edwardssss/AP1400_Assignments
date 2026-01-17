#include "cappuccino.h"
#include "sub_ingredients.h"

Cappuccino::Cappuccino(){
    this->ingredients.push_back(new Espresso(2));
    this->ingredients.push_back(new Milk(2));
    this->ingredients.push_back(new MilkFoam(1));
    this->name = "Cappuccino";
}

Cappuccino::Cappuccino(const Cappuccino& cap){
    for(auto i:cap.side_items){
        if(!(i->get_name().compare("Cinnamon"))){
            this->side_items.push_back(new Cinnamon(i->get_units()));
        }
        else if(!(i->get_name().compare("Chocolate"))){
            this->side_items.push_back(new Chocolate(i->get_units()));
        }
        else if(!(i->get_name().compare("Sugar"))){
            this->side_items.push_back(new Sugar(i->get_units()));
        }
        else if(!(i->get_name().compare("Cookie"))){
            this->side_items.push_back(new Cookie(i->get_units()));
        }
        else if(!(i->get_name().compare("Espresso"))){
            this->side_items.push_back(new Espresso(i->get_units()));
        }
        else if(!(i->get_name().compare("MilkFoam"))){
            this->side_items.push_back(new MilkFoam(i->get_units()));
        }
        else if(!(i->get_name().compare("Milk"))){
            this->side_items.push_back(new Milk(i->get_units()));
        }
        else if(!(i->get_name().compare("Water"))){
            this->side_items.push_back(new Water(i->get_units()));
        }
    }
    for(auto j:cap.ingredients){
        if(!(j->get_name().compare("Cinnamon"))){
            this->ingredients.push_back(new Cinnamon(j->get_units()));
        }
        else if(!(j->get_name().compare("Chocolate"))){
            this->ingredients.push_back(new Chocolate(j->get_units()));
        }
        else if(!(j->get_name().compare("Sugar"))){
            this->ingredients.push_back(new Sugar(j->get_units()));
        }
        else if(!(j->get_name().compare("Cookie"))){
            this->ingredients.push_back(new Cookie(j->get_units()));
        }
        else if(!(j->get_name().compare("Espresso"))){
            this->ingredients.push_back(new Espresso(j->get_units()));
        }
        else if(!(j->get_name().compare("MilkFoam"))){
            this->ingredients.push_back(new MilkFoam(j->get_units()));
        }
        else if(!(j->get_name().compare("Milk"))){
            this->ingredients.push_back(new Milk(j->get_units()));
        }
        else if(!(j->get_name().compare("Water"))){
            this->ingredients.push_back(new Water(j->get_units()));
        }
    }
    this->name = "Cappuccino";
}

Cappuccino::~Cappuccino(){
    for(auto i:this->side_items){
        delete i;
    }
    side_items.clear();
}

void Cappuccino::operator=(const Cappuccino& cap){
    if(this == &cap){
        return;
    }
    this->side_items.clear();
    this->ingredients.clear();
    for(auto i:cap.side_items){
        if(!(i->get_name().compare("Cinnamon"))){
            this->side_items.push_back(new Cinnamon(i->get_units()));
        }
        else if(!(i->get_name().compare("Chocolate"))){
            this->side_items.push_back(new Chocolate(i->get_units()));
        }
        else if(!(i->get_name().compare("Sugar"))){
            this->side_items.push_back(new Sugar(i->get_units()));
        }
        else if(!(i->get_name().compare("Cookie"))){
            this->side_items.push_back(new Cookie(i->get_units()));
        }
        else if(!(i->get_name().compare("Espresso"))){
            this->side_items.push_back(new Espresso(i->get_units()));
        }
        else if(!(i->get_name().compare("MilkFoam"))){
            this->side_items.push_back(new MilkFoam(i->get_units()));
        }
        else if(!(i->get_name().compare("Milk"))){
            this->side_items.push_back(new Milk(i->get_units()));
        }
        else if(!(i->get_name().compare("Water"))){
            this->side_items.push_back(new Water(i->get_units()));
        }
    }
    for(auto j:cap.ingredients){
        if(!(j->get_name().compare("Cinnamon"))){
            this->ingredients.push_back(new Cinnamon(j->get_units()));
        }
        else if(!(j->get_name().compare("Chocolate"))){
            this->ingredients.push_back(new Chocolate(j->get_units()));
        }
        else if(!(j->get_name().compare("Sugar"))){
            this->ingredients.push_back(new Sugar(j->get_units()));
        }
        else if(!(j->get_name().compare("Cookie"))){
            this->ingredients.push_back(new Cookie(j->get_units()));
        }
        else if(!(j->get_name().compare("Espresso"))){
            this->ingredients.push_back(new Espresso(j->get_units()));
        }
        else if(!(j->get_name().compare("MilkFoam"))){
            this->ingredients.push_back(new MilkFoam(j->get_units()));
        }
        else if(!(j->get_name().compare("Milk"))){
            this->ingredients.push_back(new Milk(j->get_units()));
        }
        else if(!(j->get_name().compare("Water"))){
            this->ingredients.push_back(new Water(j->get_units()));
        }
    }
    this->name = "Cappuccino";
}

std::string Cappuccino::get_name(){
    return this->name;
}

double Cappuccino::price(){
    size_t sum  = 0;
    for(auto i : this->side_items){
        sum += i->price();
    }
    for(auto j : this->ingredients){
        sum += j->price();
    }
    return sum;
}

void Cappuccino::add_side_item(Ingredient* side){
    this->side_items.push_back(side);
}

std::vector<Ingredient*>& Cappuccino::get_side_items(){
    return this->side_items;
}
