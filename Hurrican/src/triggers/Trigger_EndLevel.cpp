// --------------------------------------------------------------------------------------
// Der End Level Trigger
//
// Berührt ihn der Spieler so kommt er in
// die Stage, die bei Value1 angegeben ist
// --------------------------------------------------------------------------------------

#include "Trigger_EndLevel.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Konstruktor
// --------------------------------------------------------------------------------------

GegnerEndLevel::GegnerEndLevel(int Wert1, int Wert2, bool Light, int edge) : sceneryEdge(edge) {
    Handlung = GEGNER::STEHEN;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = false;
    Energy = 100;
    DontMove = true;
}

// --------------------------------------------------------------------------------------
// "Bewegungs KI"
// --------------------------------------------------------------------------------------

void GegnerEndLevel::DoKI() {
    if (Energy <= 0.0f || (NewStage == Value1 && !RunningTutorial) || Player[0].StageClearRunning)
        return;

    const auto &rect = GegnerRect[ENDLEVEL];
    const bool tutorialPipe = IsTutorialPipe(Value1, Value2);
    const bool needsPartner = !tutorialPipe && CoopNeedsPartner();
    if (!needsPartner && !RunningTutorial && !entered[0] && !entered[1] &&
        !TileEngine.IsInPlayerViews(xPos, yPos, xPos + rect.right, yPos + rect.bottom, false))
        return;

    auto passage = rect;
    auto approach = rect;
    if (sceneryEdge >= 0) {
        const int xEdge = sceneryEdge - static_cast<int>(xPos);
        const int yEdge = sceneryEdge - static_cast<int>(yPos);
        switch (Value2) {
            case AKTION_LINKS:
                passage.left = std::min(passage.left, xEdge);
                approach.right += 4 * TILESIZE_X;
                break;
            case AKTION_RECHTS:
                passage.right = std::max(passage.right, xEdge);
                approach.left -= 4 * TILESIZE_X;
                break;
            case AKTION_OBEN:
                passage.top = std::min(passage.top, yEdge);
                approach.bottom += 4 * TILESIZE_Y;
                break;
            case AKTION_UNTEN:
                passage.bottom = std::max(passage.bottom, yEdge);
                approach.top -= 4 * TILESIZE_Y;
                break;
        }
    }
    const auto overlaps = [](const PlayerClass &player, const GegnerClass &exit, const RECT_struct &area) {
        return CoopPlayerReady(player) &&
               SpriteCollision(exit.xPos, exit.yPos, area, player.xpos, player.ypos, player.CollideRect);
    };
    // Keep an arrival while that suit stays in this corridor. A player on the
    // far side of the sign can still regroup, retreat, or finish as a survivor.
    int first = NUMPLAYERS;
    for (int p = 0; p < NUMPLAYERS; ++p) {
        entered[p] = overlaps(Player[p], *this, rect) || (entered[p] && overlaps(Player[p], *this, passage));
        if (first == NUMPLAYERS && (entered[p] || (needsPartner && overlaps(Player[p], *this, approach))))
            first = p;
    }
    if (first == NUMPLAYERS)
        return;

    const GegnerClass *exitLift = nullptr;
    if (needsPartner && Value2 == AKTION_DUCKEN) {
        for (const auto &object : Gegner.enemies) {
            if (object->GegnerArt == FAHRSTUHL && object->Energy > 0.0f &&
                std::abs(object->yPos - yPos) <= TILESIZE_Y &&
                object->xPos < xPos + rect.right && object->xPos + GegnerRect[FAHRSTUHL].right > xPos) {
                exitLift = object.get();
                break;
            }
        }
    }

    if (needsPartner) {
        const auto &partner = Player[1 - first];
        auto partnerArea = approach;
        if (RunningTutorial) {
            partnerArea.left = std::min(partnerArea.left, rect.left - 3 * TILESIZE_X);
            partnerArea.right = std::max(partnerArea.right, rect.right + 3 * TILESIZE_X);
            partnerArea.top = std::min(partnerArea.top, rect.top - 2 * TILESIZE_Y);
            partnerArea.bottom = std::max(partnerArea.bottom, rect.bottom + 2 * TILESIZE_Y);
        }
        bool partnerArrived = entered[1 - first] || overlaps(partner, *this, partnerArea);
        if (exitLift) {
            // The Temple exit sets both players to crouch as the lift descends.
            partnerArrived = CoopPlayerReady(partner) && Player[first].AufPlattform == exitLift &&
                             partner.AufPlattform == exitLift;
        } else if (!partnerArrived) {
            // A wide entrance can be built out of multiple neighboring exit triggers.
            partnerArrived = std::any_of(Gegner.enemies.begin(), Gegner.enemies.end(), [&](const auto &exit) {
                return exit->GegnerArt == ENDLEVEL && exit->Energy > 0.0f &&
                       exit->Value1 == Value1 && exit->Value2 == Value2 &&
                       std::abs(exit->xPos - xPos) <= rect.right * 2 &&
                       std::abs(exit->yPos - yPos) <= rect.bottom * 2 && overlaps(partner, *exit, approach);
            });
        }

        if (!partnerArrived) {
            const auto &body = Player[first].CollideRect;
            // Leave one tile of footing between the waiting suit and the unfinished area.
            switch (Value2) {
                case AKTION_LINKS:  WaitForCoopPartner(first, CoopGateSide::Left, sceneryEdge + TILESIZE_X - body.left); break;
                case AKTION_RECHTS: WaitForCoopPartner(first, CoopGateSide::Right, sceneryEdge - TILESIZE_X - body.right); break;
                case AKTION_OBEN:   WaitForCoopPartner(first, CoopGateSide::Top, sceneryEdge + TILESIZE_Y - body.top); break;
                case AKTION_UNTEN:  WaitForCoopPartner(first, CoopGateSide::Bottom, sceneryEdge - TILESIZE_Y - body.bottom); break;
                default: WaitForCoopPartner(first); break;
            }
            return;
        }

        if (!entered[first] && !entered[1 - first])
            return;

        if (!exitLift) {
            const auto camera = TileEngine.ClampCameraOrigin({
                (Player[0].xpos + Player[1].xpos) * 0.5f + 35.0f - RENDERWIDTH / 2.0f,
                (Player[0].ypos + Player[1].ypos) * 0.5f + 40.0f - RENDERHEIGHT / 2.0f
            });
            TileEngine.XOffset = camera.x;
            TileEngine.YOffset = camera.y;
        }
    }

    if (!exitLift || TileEngine.Zustand == TileStateEnum::SCROLLBAR)
        TileEngine.ScrollLevel(TileEngine.XOffset, TileEngine.YOffset, TileStateEnum::SCROLLTOLOCK);

    Energy = 0.0f;
    for (int p = 0; p < NUMPLAYERS; ++p) {
        Player[p].FesteAktion = Value2;
        Player[p].DoFesteAktion = true;
    }
    NewStage = Value1;

    if (tutorialPipe) {
        SoundManager.PlayWave(100, 128, 11025, SOUND::MARIO);
        StageClear(false);
    } else
        StageClear(true);
}

// --------------------------------------------------------------------------------------
// EndLevel explodiert (nicht *g*)
// --------------------------------------------------------------------------------------

void GegnerEndLevel::GegnerExplode() {}
