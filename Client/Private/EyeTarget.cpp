// Expedition_158 source excerpts. Omitted lines are marked by source ranges.

// Original lines 116-146
bool EyeTarget::Try_Consume_EyeTargetHit()
{
    if(!_isEnable)
        return false;

    const Matrix worldMatrix = _transformCom->Get_WorldMatrix();

    PlayEffectDesc effectDesc {};
    effectDesc.effectName = kBreakEffectName;
    effectDesc.worldPosition = Vec3(worldMatrix._41, worldMatrix._42, worldMatrix._43);
    effectDesc.scale = Vec3(0.3f, 0.3f, 0.3f);

    CLIENT->Play_Effect(effectDesc);

    _isEnable = false;
    Set_Visible(false);

    if(_colliderCom)
    {
        _colliderCom->Set_IsActive(false);
        _colliderCom->Clear_Overlap();
        GAME->Unregister_PhysXCollider(_colliderCom.get());
    }

    if(_effectCom)
        _effectCom->Stop_AllAttachedEffects();
    
    OnDestroyed.Broadcast();

    return true;
}
