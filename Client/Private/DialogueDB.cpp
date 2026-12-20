// Expedition_158 source excerpts. Omitted lines are marked by source ranges.

// Original lines 22-54
void DialogueDB::LoadFromFile(const string& filePath)
{
    ifstream file(filePath);
    if (!file.is_open())
        return;

    json jsonData{};
    file >> jsonData;

    _dialogueMap.clear();

    if (!jsonData.contains("dialogues") || !jsonData["dialogues"].is_array())
        return;

    for (const auto& dialogueJson : jsonData["dialogues"])
    {
        DialogueData dialogueData{};
        dialogueData.dialogueKey = dialogueJson.value("dialogueKey", "");
        dialogueData.displayName = dialogueJson.value("displayName", "");
        const string restoreToStartAnimation = dialogueJson.value("restoreToStartAnimation", string("false"));
        dialogueData.restoreToStartAnimation = (restoreToStartAnimation == "true");
        if (dialogueData.dialogueKey.empty())
            continue;

        if (dialogueJson.contains("lines") && dialogueJson["lines"].is_array())
        {
            for (const auto& lineJson : dialogueJson["lines"])
            {
                DialogueLine line{};
                line.lineIndex = lineJson.value("lineIndex", 0);
                line.text = String::ToWString(lineJson.value("text", ""));
                line.cameraPresetId = lineJson.value("cameraPresetId", "");
                line.soundCueId = lineJson.value("soundCueId", "");

// Original lines 56-84
                line.nextLineIndex = lineJson.value("nextLineIndex", -1);
                line.speakerAnimationKey = lineJson.value("speakerAnimationKey", "");
                line.speakerOffsetY = lineJson.value("speakerOffsetY", 0.f);
                if (const string speakerRoleName = lineJson.value("speakerRole", string{}); !speakerRoleName.empty())
                {
                    if (const auto parsedSpeakerRole = magic_enum::enum_cast<DialogueActorRole>(speakerRoleName); parsedSpeakerRole.has_value())
                        line.speakerRole = parsedSpeakerRole.value();
                }

                if (lineJson.contains("choices") && lineJson["choices"].is_array())
                {
                    for (const auto& choiceJson : lineJson["choices"])
                    {
                        DialogueChoice choice{};
                        choice.text = choiceJson.value("text", "");
                        choice.action = choiceJson.value("action", "");
                        choice.nextLineIndex = choiceJson.value("nextLineIndex", -1);
                        choice.resumeDialogueKey = choiceJson.value("resumeDialogueKey", "");
                        line.choices.push_back(move(choice));
                    }
                }

                dialogueData.lines.push_back(move(line));
            }
        }

        _dialogueMap[dialogueData.dialogueKey] = move(dialogueData);
    }
}
