#include "config.hpp"

const Config::Properties &Config::getProperties() const
{
    return sky;
}
const Config::Preferences &Config::getPreferences() const
{
    return editor;
}

Config::Properties &Config::editProperties()
{
    sky.dirty = true;
    return sky;
}
Config::Preferences &Config::editPreferences()
{
    editor.dirty = true;
    return editor;
}