// Expedition_158 source excerpts. Omitted lines are marked by source ranges.

// Original lines 1715-1757
    const bool isTransitionFinished = t >= 1.f;
    const bool isModeChanging = _currentRequest.mode != _poseTransition.targetRequest.mode;
    if (!isTransitionFinished)
    {
        if (const BattleCameraDriftProfile* targetDrift = Resolve_RuntimeDriftProfile(_poseTransition.targetRequest))
        {
            if (!isModeChanging)
                _runtimeDrift.elapsed += clampedDelta;

            const float driftElapsed = isModeChanging ? _poseTransition.elapsed : _runtimeDrift.elapsed;
            Apply_RuntimeDriftProfile(blended, *targetDrift, driftElapsed, t);
        }

        Apply_ClipShake(blended, clipSample, _clipShakeTime);
        Apply_RuntimeShake(blended, timeDelta);
        Apply_EvaluatedPoseWithDOF(blended, _poseTransition.targetRequest.mode);
        GAME->UpdateFrustum(*GAME->Get_Transform(D3DTS::View), *GAME->Get_Transform(D3DTS::Proj));
        return;
    }

    const BattleCameraMode previousMode = _currentRequest.mode;
    _poseTransition.active = false;
    _currentRequest = _poseTransition.targetRequest;
    _currentPreset = _poseTransition.targetPreset;
    _targetPreset = _poseTransition.targetPreset;
    if (const BattleCameraDriftProfile* drift = Resolve_RuntimeDriftProfile(_currentRequest))
        Refresh_RuntimeDriftFromProfile(*drift, previousMode != _currentRequest.mode);
    if (previousMode != _currentRequest.mode)
        _runtimeDrift.elapsed = std::max(0.f, _poseTransition.elapsed - clampedDelta);
    _targetTransform = _currentRequest.subject ? _currentRequest.subject->Get_Transform() : nullptr;
    _smoothedTargetPos = _poseTransition.targetSmoothedTargetPos;
    _prevTargetPos = _poseTransition.targetPrevTargetPos;
    _enemyPos = _poseTransition.targetEnemyAttackSubjectPos;
    _playerPos = _poseTransition.targetEnemyAttackOpponentPos;
    _playerAttackSubjectPos = _poseTransition.targetPlayerAttackSubjectPos;
    _playerAttackOpponentPos = _poseTransition.targetPlayerAttackOpponentPos;
    _isFirstUpdate = true;

    Apply_RuntimeDrift(blended, timeDelta);
    Apply_ClipShake(blended, clipSample, _clipShakeTime);
    Apply_RuntimeShake(blended, timeDelta);
    Apply_EvaluatedPoseWithDOF(blended, _currentRequest.mode);
    GAME->UpdateFrustum(*GAME->Get_Transform(D3DTS::View), *GAME->Get_Transform(D3DTS::Proj));
