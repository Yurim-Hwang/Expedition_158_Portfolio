// Expedition_158 source excerpts. Omitted lines are marked by source ranges.

// Original lines 1842-1918
void BattleCameraPreview_View::Render_TransitionPreviewPanel()
{
    ImGui::Separator();
    ImGui::TextDisabled("Preset Transition Preview");

    if (ImGui::Button("Load Camera Json##TransitionPreview"))
    {
        Refresh_AuthoringFileList();
        _selectedAuthoringFileIndex = -1;
        ImGui::OpenPopup("Load Battle Camera Json");
    }

    ImGui::SameLine();
    ImGui::Checkbox("Loop", &_transitionPreviewLoop);
    ImGui::SameLine();
    ImGui::Checkbox("Auto Follow Active Step", &_transitionPreviewAutoFollowActiveStep);

    const float totalSequenceDuration = Get_TransitionSequenceDuration();
    if (totalSequenceDuration > 0.f)
    {
        const int totalFrame = std::max(1, static_cast<int>(std::round(totalSequenceDuration * kBattleClipPreviewFps)));
        int sequenceFrame = std::clamp(
            static_cast<int>(std::round(_transitionPreviewSequenceTimeSec * kBattleClipPreviewFps)),
            0,
            totalFrame);

        if (ImGui::Button("Prev Frame"))
        {
            Stop_TransitionPreviewPlayback();
            sequenceFrame = std::max(0, sequenceFrame - 1);
            _transitionPreviewSequenceTimeSec = static_cast<float>(sequenceFrame) / kBattleClipPreviewFps;
            Scrub_TransitionSequence(_transitionPreviewSequenceTimeSec);
        }

        ImGui::SameLine();
        if (ImGui::Button("Next Frame"))
        {
            Stop_TransitionPreviewPlayback();
            sequenceFrame = std::min(totalFrame, sequenceFrame + 1);
            _transitionPreviewSequenceTimeSec = static_cast<float>(sequenceFrame) / kBattleClipPreviewFps;
            Scrub_TransitionSequence(_transitionPreviewSequenceTimeSec);
        }

        ImGui::SameLine();
        ImGui::TextDisabled("Frame %d / %d", sequenceFrame, totalFrame);

        ImGui::SetNextItemWidth(320.f);
        if (ImGui::SliderFloat("Sequence Time", &_transitionPreviewSequenceTimeSec, 0.f, totalSequenceDuration, "%.2f s"))
        {
            Stop_TransitionPreviewPlayback();
            Scrub_TransitionSequence(_transitionPreviewSequenceTimeSec);
        }
    }

    if (ImGui::Button(_transitionPreviewPlaying ? "Pause Transition" : "Play Transition"))
    {
        if (_transitionPreviewPlaying)
            Stop_TransitionPreviewPlayback();
        else
            Start_TransitionPreviewPlayback();
    }

    ImGui::SameLine();
    if (ImGui::Button("Restart Sequence"))
    {
        Stop_TransitionPreviewPlayback();
        Start_TransitionPreviewPlayback();
    }

    ImGui::SameLine();
    if (ImGui::Button("Reset To Step 0") && !_transitionPreviewSteps.empty())
    {
        Stop_TransitionPreviewPlayback();
        _transitionPreviewSequenceTimeSec = 0.f;
        _transitionPreviewActiveStepIndex = 0;
        Rebuild_TransitionPreviewStepAtTime(0, 0.f);
    }
