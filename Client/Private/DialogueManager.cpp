// Expedition_158 source excerpts. Omitted lines are marked by source ranges.

// Original lines 140-150

        if (Shared<TransformCom> npcTransform = npc->Get_Transform())
        {
            _startNpcRotation = npcTransform->Get_WorldRotationEuler();
            _hasStartNpcRotation = true;
        }
        else
        {
            _startNpcRotation = Vec3::Zero;
            _hasStartNpcRotation = false;
        }

// Original lines 206-211
        if (restoreWorldState && _hasStartNpcRotation)
        {
            if (Shared<TransformCom> npcTransform = npc->Get_Transform())
                npcTransform->Set_WorldRotationEuler(_startNpcRotation);
        }

