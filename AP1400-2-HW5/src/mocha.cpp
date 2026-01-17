#include "mocha.h"
#include "sub_ingredients.h"

Mocha::Mocha(){
    this->ingredients.push_back(new Espresso(2));
    this->ingredients.push_back(new Milk(2));
    this->ingredients.push_back(new MilkFoam(1));
    this->ingredients.push_back(new Chocolate(1));
    this->name = "Mocha";
}

Mocha::Mocha(const Mocha& cap){
    for(auto i:cap.ingredients){
        this->ingredients.push_back(i);
    }
    this->name = "Mocha";
}

Mocha::~Mocha(){
    for(auto i:this->side_items){
        delete i;
    }
    side_items.clear();
}

void Mocha::operator=(const Mocha& cap){
    for(auto i:cap.side_items){
        this->side_items.push_back(i);
    }
    for(auto j:cap.ingredients){
        this->ingredients.push_back(j);
    }
    this->name = "Mocha";
}

std::string Mocha::get_name(){
    return this->name;
}

double Mocha::price(){
    size_t sum  = 0;
    for(auto i : this->side_items){
        sum += i->price();
    }
    for(auto j : this->ingredients){
        sum += j->price();
    }
    return sum;
}

void Mocha::add_side_item(Ingredient* side){
    this->side_items.push_back(side);
}

std::vector<Ingredient*>& Mocha::get_side_items(){
    return this->side_items;
}
