#pragma once

#include "core.hpp"

#include "atmosphere_ui.hpp"
#include "sun_ui.hpp"
#include "clouds_ui.hpp"

class PropertiesUi
{
private:
    Core *core;

    AtmosphereUi atmosphereUi{*core};
    SunUi sunUi{*core};
    CloudsUi cloudsUi{*core};

public:
    PropertiesUi(Core &core);
    void build();
};