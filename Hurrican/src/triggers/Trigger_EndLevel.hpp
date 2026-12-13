#ifndef _TRIGGER_ENDLEVEL_HPP_
#define _TRIGGER_ENDLEVEL_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerEndLevel : public GegnerClass {
    int sceneryEdge;
    bool entered[2]{};

  public:
    GegnerEndLevel(int Wert1,
                   int Wert2, bool Light, int edge);
    void GegnerExplode() override;  // Gegner explodiert
    void DoKI() override;           // Gegner individuell mit seiner
    // eigenen kleinen KI bewegen
};

#endif
