#include <iostream>
#include <string>
#include <memory>

#include "TurretBuilder.h"
#include "Director.h"

int main(int argc , char* argv[])
{
    Director d;
    std::unique_ptr<TurretBuilder> tb = std::make_unique<TurretBuilder>();
    d.setBuilder(tb.get());
    d.buildMinimalTurret();

    std::unique_ptr<Turret> t = tb->getProduct();

    t->run();
    //t->goIdle();
    
    return 0;
}
