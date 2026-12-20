// Expedition_158 source excerpts. Omitted lines are marked by source ranges.

// Original lines 60-66

    if (_isActive)
        return;

    if (FAILED(Ensure_PreviewCamera()) || FAILED(Ensure_PreviewCharacters()))
        return;


// Original lines 68-76
    {
        if (entry.player)
            entry.player->Set_Visible(true);
    }

    _previewCamera->Reset_ToStartPos();
    CLIENT->Request_Preview();

    _isActive = true;

// Original lines 85-94
    if (!_isActive)
        Begin_Preview(panel);

    if (!_isActive || _previewCamera == nullptr)
        return;

    const int32 heroIndex = static_cast<int32>(heroId);
    if (heroIndex < 0 || heroIndex >= static_cast<int32>(_previewHeroes.size()))
        return;


// Original lines 101-110
    const auto preset = CLIENT->Get_Preset(heroId, panel);
    _previewCamera->Set_Preset(preset);
    _previewCamera->Set_TargetTransform(entry.player->Get_Transform());
}

void UIPreviewManager::Hide_Preview()
{
    if (!_isActive)
        return;


// Original lines 120-125
    CLIENT->Restore_PreviousCamera();

    if (_previewCamera)
        _previewCamera->Set_TargetTransform(nullptr);

    _isActive = false;

// Original lines 246-254
HRESULT UIPreviewManager::Spawn_PreviewCharacter()
{
    const vector<HeroPartyEntry>& partyEntries = CLIENT->Get_HeroEntries();
    if (partyEntries.empty())
        return S_OK;

    _previewHeroes.clear();
    _previewHeroes.resize(static_cast<size_t>(HeroId::END));


// Original lines 266-271

        auto object = Spawn_Prefab::Prefab(prefabName)
            .AtLevel(ETOI(LevelType::Static))
            .InLayer(_previewLayerTag)
            .Spawn();

