namespace
{
	REL::Relocation<bool(RE::TESForm*)> func;

	bool HideBarterMenuGold(RE::TESForm* a_form)
	{
		return (!a_form || !a_form->IsGold() || RE::UI::GetSingleton()->GetMenu(RE::BarterMenu::MENU_NAME)) && func(a_form);
	}
}

SKSE_PLUGIN_LOAD(const SKSE::LoadInterface* a_skse)
{
	SKSE::Init(a_skse, { .trampoline = true, .trampolineSize = 14 });
	const auto target = REL::RelocationID(50941, 51818).address() + REL::Relocate(0x105, 0xEA);
	if (*reinterpret_cast<const std::uint8_t*>(target) == 0xE8) {
		func = SKSE::GetTrampoline().write_call<5>(target, HideBarterMenuGold);
		SKSE::log::info("Installed inventory gold hook");
	} else {
		SKSE::log::error("Install error");
	}
	return true;
}
