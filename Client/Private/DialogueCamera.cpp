// Expedition_158 source excerpts. Omitted lines are marked by source ranges.

// Original lines 160-199
void DialogueCamera::Capture_AnchorPose()
{
    Shared<TransformCom> anchorTransform = _anchorTransformCom.lock();
    if (anchorTransform == nullptr)
        anchorTransform = _speakerTransformCom.lock();

    if (anchorTransform == nullptr)
    {
        _hasCapturedAnchorPose = false;
        return;
    }

    _capturedAnchorPos = anchorTransform->Get_WorldPosition();
    _capturedAnchorForward = anchorTransform->Get_WorldForward();

    Shared<TransformCom> listenerTransform = _listenerTransformCom.lock();
    if (listenerTransform != nullptr)
    {
        Vec3 toListener = listenerTransform->Get_WorldPosition() - _capturedAnchorPos;
        toListener.y = 0.f;
        if (toListener.LengthSquared() > 0.0001f)
            _capturedAnchorForward = toListener;
    }

    _hasCapturedAnchorPose = true;
}

void DialogueCamera::Snap_ToDialogueTargets()
{
    Vec3 desiredEye = Vec3::Zero;
    Vec3 desiredLookAt = Vec3::Zero;
    if (!Try_ResolveDialoguePose(desiredEye, desiredLookAt))
        return;

    float finalRollOffset = _currentPreset.rollOffset;
    Apply_DriftToPose(_driftTimeSec, desiredEye, desiredLookAt, finalRollOffset);
    Apply_ImmediatePose(desiredEye, desiredLookAt);
}

void DialogueCamera::Apply_ImmediatePose(const Vec3& eye, const Vec3& lookAt)
