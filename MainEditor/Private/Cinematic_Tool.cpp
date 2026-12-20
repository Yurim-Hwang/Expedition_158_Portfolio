// Expedition_158 source excerpts. Omitted lines are marked by source ranges.

// Original lines 873-903
void Cinematic_Tool::Render_CinematicTab()
{
    Clear_BattleClipPreviewState();
    Ensure_DefaultTrack();
    Clamp_Selection();

    if (ImGui::BeginTable("##CinematicToolLayout", 2, ImGuiTableFlags_Resizable | ImGuiTableFlags_SizingStretchProp))
    {
        ImGui::TableSetupColumn("Timeline", ImGuiTableColumnFlags_WidthStretch, 2.2f);
        ImGui::TableSetupColumn("Controls", ImGuiTableColumnFlags_WidthStretch, 1.0f);

        ImGui::TableNextColumn();
        ImGui::BeginChild("##SequencerPanel", ImVec2(0.f, 0.f), true);
        Draw_SectionHeader("Timeline");
        ImGui::TextDisabled("Left click : select / drag keyframe");
        ImGui::TextDisabled("Double click : expand selected key editor");
        ImGui::TextDisabled("Right click row : insert keyframe at clicked frame");
        ImGui::Spacing();
        Render_ImSequencer();
        ImGui::EndChild();

        ImGui::TableNextColumn();
        ImGui::BeginChild("##CinematicRightPanel", ImVec2(0.f, 0.f), false);
        Render_RightPanel();
        ImGui::EndChild();

        ImGui::EndTable();
    }

    Render_InsertKeyframePopup();
}
