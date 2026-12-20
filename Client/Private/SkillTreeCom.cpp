// Expedition_158 source excerpts. Omitted lines are marked by source ranges.

// Original lines 34-78
void SkillTreeCom::TryUnlock(const string& skillId)
{
    if(!CanUnlock(skillId))
     return;

    auto skillTreeDesc = CLIENT->Get_SkillTreeDesc(skillId);

    if(!skillTreeDesc)
        return;

    auto owner = _owner.lock();

    if(!owner)
        return;

    auto playerStatCom = owner->Get_Component<PlayerStatCom>();

    if(!playerStatCom)
        return;
   
   auto & runtimeStat = playerStatCom->Get_PlayerRuntimeStat();
   runtimeStat.CurSkillPoint -= skillTreeDesc->unlockCost;
   _unlockedSkillId.push_back(skillId);
    
}

bool SkillTreeCom::CanUnlock(const string& skillId)
{
    auto skillTreeDesc = CLIENT->Get_SkillTreeDesc(skillId);

    if (!skillTreeDesc)
        return false;

    auto owner = _owner.lock();
    if (!owner)
        return false;

    Shared<PlayerStatCom> playerStatCom = owner->Get_Component<PlayerStatCom>();

    if (!playerStatCom)
        return false;

    return HasEnoughSkillPoint(skillId) && HasRequiredSkill(skillId) == 1;
}


// Original lines 146-169
bool SkillTreeCom::HasRequiredSkill(const string& skillId)
{
    auto requirementDesc = CLIENT->Get_SkillTreeRequirementData();

    if (!requirementDesc)
        return false;

    auto iter = requirementDesc->find(skillId);

    if(iter == requirementDesc->end())
        return true;

   const auto& requirementSkills = iter->second;

    for( auto requirement : requirementSkills)
    {
        auto unlockedSkillIter = find(_unlockedSkillId.begin(), _unlockedSkillId.end(), requirement);

        if(unlockedSkillIter != _unlockedSkillId.end())
            return true;
    }

    return false;
}
