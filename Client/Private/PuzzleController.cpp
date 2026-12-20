// Expedition_158 source excerpts. Omitted lines are marked by source ranges.

// Original lines 39-56
void PuzzleController::BeginPlay()
{
    __super::BeginPlay();

    Collect_EyeTargets();
    Collect_BridgeObject();

    for(const Shared<EyeTarget>& eyeTarget : _eyeTargets)
    {
        if(!eyeTarget)
            continue;

        eyeTarget->OnDestroyed.Add([this]()
        {
            ++ _destroyedCount;

            if(_destroyedCount >= static_cast<int>(_eyeTargets.size()))
            {

// Original lines 69-81
            }
        });
    }
}

void PuzzleController::Update(float timeDelta)
{
    __super::Update(timeDelta);

    if(GAME->KeyPress(KEY_TYPE::F6))
        Reset_Puzzle();

    if(!_isBridgeMoving)

// Original lines 157-170
    _bridgeMoveElapsed += timeDelta;

    float t = _bridgeMoveElapsed / _bridgeMoveDuration;
    t = Math::GetSmoothStepRatio(t);
    Vec3 lerpedPos = Vec3::Lerp(_bridgeStartPos, _bridgeTargetPos, t);
    Vec3 lerpedRot = Vec3::Lerp(_bridgeStartRot, _bridgeTargetRot, t);

    _bridgeObject->Get_Transform()->Set_WorldPosition(lerpedPos);
    _bridgeObject->Get_Transform()->Set_WorldRotationEuler(lerpedRot);

    if(_bridgeMoveElapsed >= _bridgeMoveDuration)
    {
        _bridgeMoveElapsed = _bridgeMoveDuration;
        _isBridgeMoving = false;
