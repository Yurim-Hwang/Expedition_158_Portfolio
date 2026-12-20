// Expedition_158 source excerpts. Omitted lines are marked by source ranges.

// Original lines 122-126
        }

        if (action.GetCurAnimIndex() < action.GetSkillData().AnimPhases.size())
        {
            const Client::BattleActionPhase& phase = action.GetSkillData().AnimPhases[action.GetCurAnimIndex()];

// Original lines 128-137
            event.clipId = !_clipId.empty() ? _clipId : phase.cameraClipId;
        }

    }
    event.useClip = _useClip;
    event.restartClip = _restartClip;
    event.keepCurrentClip = _keepCurrentClip;
    event.skipIfParryActive = _skipIfParryActive;

    GAME->Get_EventBus().Publish(event);
