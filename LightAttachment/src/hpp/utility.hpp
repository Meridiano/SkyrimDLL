#pragma once

namespace LiAtUtility {

	static RE::NiUpdateData updateData{ 0.0F, RE::NiUpdateData::Flag::kDirty };

	bool IsPC1stPerson() {
		static auto camera = RE::PlayerCamera::GetSingleton();
		static auto id = REL::VariantID(21147, 21600, 0x2ED9A0);
		static REL::Relocation<bool(*)(RE::PlayerCamera*, std::int64_t, std::int64_t, double*)> function{ id };
		double value = 0.0;
		function(camera, 0, 0, &value);
		return (value != 0.0);
	}

	void GetObjectsByName(RE::NiAVObject* obj, auto& names, auto& result) {
		if (obj) {
			for (auto& name : names) if (obj->name == name) {
				result.insert(obj);
				break;
			}
			auto node = obj->AsNode();
			if (node) for (auto& child : node->children) GetObjectsByName(child.get(), names, result);
		}
	}

	void ProcessLight(RE::PlayerCharacter* player) {
		static std::vector<RE::BSFixedString> names = {
			"AttachLight",
			"NPC L MagicNode [LMag]",
			"NPC R MagicNode [RMag]"
		};
		std::set<RE::NiAVObject*> lights;
		GetObjectsByName(player->Get3D(true), names, lights);
		for (auto light : lights) if (auto lightNode = light->AsNode(); lightNode) {
			for (auto& child : lightNode->children) if (auto lightObject = child.get(); lightObject) {
				if (std::string name = lightObject->name.data(); name.ends_with(" PtLight")) {
					// get node data
					auto nodeT = lightNode->world.translate;
					auto nodeS = lightNode->world.scale;
					auto vNode = nodeT * nodeS;
					// get object data
					auto vObject = lightObject->world.translate * lightObject->world.scale;
					// check for difference
					bool varA = (vNode - vObject).Length() > 0.5F;
					bool varB = vNode.Length() + vObject.Length() < 0.5F;
					if (varA || varB) {
						// push
						lightObject->world.translate = nodeT;
						lightObject->world.scale = nodeS;
						// update
						lightObject->Update(updateData);
					}
				}
			}
		}
	}

}
