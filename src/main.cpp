namespace
{
	REL::Relocation<bool(RE::TESForm*)> func;

	bool HideBarterMenuGold(RE::TESForm* a_form)
	{
		const auto ui = RE::UI::GetSingleton();
		const bool hide = a_form && a_form->IsGold() && !(ui && ui->GetMenu(RE::BarterMenu::MENU_NAME));
		return !hide && func(a_form);
	}
}

SKSE_PLUGIN_LOAD(const SKSE::LoadInterface* a_skse)
{
	SKSE::Init(a_skse, { .trampoline = true, .trampolineSize = 14 });
	const REL::Relocation<std::uintptr_t> target{ REL::RelocationID(50941, 51818), REL::Relocate(0x105, 0xEA) };
	const auto opcode = *reinterpret_cast<const std::uint8_t*>(target.address());
	if (opcode == 0xE8) {
		func = SKSE::GetTrampoline().write_call<5>(target.address(), HideBarterMenuGold);
		SKSE::log::info("Installed inventory gold hook");
	} else {
		SKSE::log::error("Install error");
	}
	return true;
}
