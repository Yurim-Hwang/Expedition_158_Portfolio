// Expedition_158 source excerpts. Omitted lines are marked by source ranges.

// Original lines 1421-1427
{
    while (_nextEventIndex < static_cast<int>(_sequence.eventTrack.size()))
    {
        const CINEMATIC_EVENT& event = _sequence.eventTrack[_nextEventIndex];
        if (event.frame > currentFrame)
            break;


// Original lines 1437-1443
{
    if (const auto* spawn = get_if<CinematicSpawnEventData>(&event.payload))
    {
        Execute_SpawnEvent(event.targetId, *spawn);
    }
    else if (const auto* playAnim = get_if<CinematicPlayAnimEventData>(&event.payload))
    {

// Original lines 1451-1468
    else if (const auto* playSound = get_if<CinematicPlaySoundEventData>(&event.payload))
    {
        if (!suppressTransientEffects)
            Execute_PlaySoundEvent(event.targetId, *playSound);
    }
    else if (get_if<CinematicDespawnEventData>(&event.payload) != nullptr)
    {
        Execute_DespawnEvent(event.targetId, CinematicDespawnEventData{});
    }
    else if (const auto* partVisibility = get_if<CinematicPartVisibilityEventData>(&event.payload))
    {
        Execute_PartVisibilityEvent(event.targetId, *partVisibility);
    }
    else if (const auto* worldTimeScale = get_if<CinematicWorldTimeScaleEventData>(&event.payload))
    {
        Execute_WorldTimeScaleEvent(*worldTimeScale);
    }
}
