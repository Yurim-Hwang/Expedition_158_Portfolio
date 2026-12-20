// Expedition_158 source excerpts. Omitted lines are marked by source ranges.

// Original lines 23-35
void AN_CameraShake::Execute(const AnimNotifyContext& context)
{
    EvtBattleCameraShake event {};
    event.amplitude = _amplitude;
    event.duration = _duration;
    event.strengthScale = _strengthScale;
    event.verticalRatio = _verticalRatio;
    event.frequencyX = _frequencyX;
    event.frequencyY = _frequencyY;
    event.decayRateX = _decayRateX;
    event.decayRateY = _decayRateY;
    GAME->Get_EventBus().Publish(event);
}
