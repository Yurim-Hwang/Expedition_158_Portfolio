// Expedition_158 source excerpts. Omitted lines are marked by source ranges.

// Original lines 88-125
void CameraDirector::Request_BattleTurn()
{
    if(GAME->Is_ActiveCameraType(ObjectType::BattleTurnCamera))
        return;

    auto camera = GAME->Get_ActiveCamera();

    if(camera == nullptr)
        return;

    if(GAME->Activate_CameraByType(ObjectType::BattleTurnCamera))
    {
        _previousCamera = camera;
    }
}

Shared<DialogueCamera>  CameraDirector::Request_DialogueCamera()
{
    Shared<Camera> currentCamera = nullptr;

    if(GAME->Is_ActiveCameraType(ObjectType::DialogueCamera))
    {
        return dynamic_pointer_cast<DialogueCamera>(GAME->Get_ActiveCamera());
    }

    currentCamera = GAME->Get_ActiveCamera();

    if(currentCamera == nullptr)
        return nullptr;

    auto dialogueCamera = CLIENT->Ensure_DialogueCamera();

    if(!GAME->Activate_CameraByType(ObjectType::DialogueCamera))
      return nullptr;

    _previousCamera = currentCamera;
    return dialogueCamera;
}
