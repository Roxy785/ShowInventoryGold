namespace
{
	struct HideBarterMenuGold
	{
		static bool thunk(RE::TESForm* a_form)
		{
			const auto ui = RE::UI::GetSingleton();
			if (a_form && a_form->IsGold() && (!ui || !ui->GetMenu(RE::BarterMenu::MENU_NAME))) {
				return false;
			}
			return func(a_form);
		}
		static inline REL::Relocation<decltype(thunk)> func;
	};

	void InstallInventoryGold()
	{
		const REL::Relocation<std::uintptr_t> target{
			REL::RelocationID(50941, 51818),
			REL::Relocate(0x105, 0xEA)
		};
		const auto opcode = *reinterpret_cast<const std::uint8_t*>(target.address());
		if (opcode != 0xE8) {
			logger::warn("Patch skipped. Opcode: {:02X}", opcode);
			return;
		}
		HideBarterMenuGold::func = SKSE::GetTrampoline().write_call<5>(target.address(), HideBarterMenuGold::thunk);
		logger::info("Installed inventory gold hook");
	}
}

SKSE_PLUGIN_LOAD(const SKSE::LoadInterface* a_skse)
{
	SKSE::InitInfo info;
	info.trampoline = true;
	info.trampolineSize = 14;
	SKSE::Init(a_skse, info);
	InstallInventoryGold();
	return true;
}
