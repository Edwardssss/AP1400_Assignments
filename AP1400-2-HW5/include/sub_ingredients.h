#ifndef SUB_INGREDIENTS_H
#define SUB_INGREDIENTS_H

#include "ingredient.h"

#define DEFCLASS(sub_ingredients,value) \
class sub_ingredients : public Ingredient \
{ \
public: \
    sub_ingredients(size_t units) : Ingredient{value, units} \
    { \
        this->name = #sub_ingredients; \
    } \
    virtual std::string get_name() {return this->name;} \
};

DEFCLASS(Cinnamon, 5);
DEFCLASS(Chocolate, 5);
DEFCLASS(Sugar, 1);
DEFCLASS(Cookie, 10);
DEFCLASS(Espresso, 15);
DEFCLASS(Milk, 10);
DEFCLASS(MilkFoam, 5);
DEFCLASS(Water, 1);

#endif // SUB_INGREDIENTS_H
