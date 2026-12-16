#pragma once

#include "core.hpp"

#include "atmosphere_ui.hpp"
#include "sun_ui.hpp"
#include "clouds_ui.hpp"

class PropertiesUi
{
private:
    Core *core;

    bool *propertiesOpen;

    AtmosphereUi atmosphereUi{*core};
    SunUi sunUi{*core};
    CloudsUi cloudsUi{*core};

public:
    PropertiesUi(
        Core &core,
        bool *propertiesOpen
    );
    void build();
};