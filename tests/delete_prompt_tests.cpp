#include "../src/plugin.cpp"
#include "../src/map_seed_selector.cpp"

#include <iostream>

namespace DeletePromptTests {

D2RL::PluginContext context{};
D2RL::WidgetService widgets{};
D2RL::PanelService panels{};
D2RL::ResourceService resources{};
std::vector<std::string> events;
bool listVisible{};
bool coveredPrompt{};
bool allowClose{};
bool allowOpen{};
int failures{};
int checks{};

void Check(bool condition, const char* message) {
    ++checks;
    if (!condition) {
        ++failures;
        std::cerr << message << '\n';
    }
}

D2RL::Widgets::Result __cdecl Dispatch(
        const D2RL::PluginContext*,
        const D2RL::Widgets::UiAction* action) noexcept {
    if (std::string_view(action->target) != "PanelManager"
            || std::string_view(action->command) != "ClosePanel"
            || std::string_view(action->text) != "DropdownListContents") {
        return D2RL::Widgets::Result::Unsupported;
    }
    events.emplace_back("close-native-list");
    if (!allowClose) return D2RL::Widgets::Result::Unavailable;
    listVisible = false;
    return D2RL::Widgets::Result::Success;
}

D2RL::Panels::Result __cdecl Close(
        const D2RL::PluginContext*,
        D2RL::Panels::RegistrationHandle panel) noexcept {
    if (panel != OptionsPanelHandle) {
        return D2RL::Panels::Result::InvalidArgument;
    }
    events.emplace_back("close-fallback-list");
    if (!allowClose) return D2RL::Panels::Result::Unavailable;
    listVisible = false;
    return D2RL::Panels::Result::Success;
}

D2RL::Panels::Result __cdecl Open(
        const D2RL::PluginContext*,
        D2RL::Panels::RegistrationHandle panel) noexcept {
    if (panel != DeleteSeedDialogPanelHandle) {
        return D2RL::Panels::Result::InvalidArgument;
    }
    events.emplace_back("open-confirmation");
    coveredPrompt = listVisible;
    return allowOpen ? D2RL::Panels::Result::Success
        : D2RL::Panels::Result::Unavailable;
}

D2RL::Resources::Result __cdecl Register(
        const D2RL::PluginContext*,
        const D2RL::Resources::ResourceRegistration*,
        D2RL::Resources::RegistrationHandle* handle) noexcept {
    *handle = 27;
    return D2RL::Resources::Result::Success;
}

D2RL::Resources::Result __cdecl Unregister(
        const D2RL::PluginContext*,
        D2RL::Resources::RegistrationHandle) noexcept {
    return D2RL::Resources::Result::Success;
}

void Reset(bool native, bool above = false) {
    widgets = {};
    widgets.dispatchUiAction = Dispatch;
    panels = {};
    panels.closePanel = Close;
    panels.openPanel = Open;
    resources = {};
    resources.registerResource = Register;
    resources.unregisterResource = Unregister;

    ::Context = &context;
    WidgetService = &widgets;
    PanelService = &panels;
    ResourceService = &resources;
    NativeDropdownAvailable = native;
    DesiredPanelOpen.store(true);
    AddSeedDialogOpen.store(false);
    CurrentSeedPanelOpen.store(false);
    DeleteSeedDialogOpen.store(false);
    DeleteSeedDialogLayoutLoaded.store(false);
    DeleteSeedDialogPanelHandle = 23;
    DeleteSeedDialogLayoutHandle = D2RL::Resources::InvalidHandle;
    OptionsPanelHandle = native ? D2RL::Panels::InvalidHandle : 19;
    DropdownExpanded.store(true);
    PendingDeleteSeedIndex.store(static_cast<std::size_t>(-1));
    ActivePanelSlot = 0;

    MapSeedSelector::Context = &context;
    MapSeedSelector::Seeds = {{"Meph", "Meph", 1056279548U}};
    MapSeedSelector::SelectedChoice = 1;
    MapSeedSelector::SeedExpandDirection = above
        ? MapSeedSelector::ExpandDirection::Above
        : MapSeedSelector::ExpandDirection::Below;
    gSelectedMapSeed = 1056279548;

    events.clear();
    listVisible = true;
    coveredPrompt = false;
    allowClose = true;
    allowOpen = true;
}

void SuccessfulOpen(bool native, bool above) {
    Reset(native, above);
    OpenDeleteSeedDialog(&context, 0);
    Check(events == std::vector<std::string>{
        native ? "close-native-list" : "close-fallback-list",
        "open-confirmation"}, "List must close before confirmation opens");
    Check(!coveredPrompt, "Expanded list covered the delete prompt");
    Check(DeleteSeedDialogOpen.load(), "Confirmation did not open");
    Check(!DropdownExpanded.load(), "Expanded flag was not cleared");
    Check(PendingDeleteSeedIndex.load() == 0, "Incorrect seed pending deletion");
    Check(MapSeedSelector::SelectedChoice == 1
        && gSelectedMapSeed == 1056279548, "Right-click changed the selected seed");
    Check(ActivePanelSlot == 0, "Opening confirmation consumed a selector cache slot");
}

int Run() {
    SuccessfulOpen(true, false);
    SuccessfulOpen(true, true);
    SuccessfulOpen(false, false);
    SuccessfulOpen(false, true);

    for (bool native : {false, true}) {
        Reset(native);
        allowClose = false;
        OpenDeleteSeedDialog(&context, 0);
        Check(events.size() == 1 && !DeleteSeedDialogOpen.load(),
            "Confirmation opened after list dismissal failed");
        Check(DropdownExpanded.load(), "Failed dismissal cleared the expanded flag");
    }

    Reset(true);
    widgets.dispatchUiAction = nullptr;
    OpenDeleteSeedDialog(&context, 0);
    Check(events.empty() && !DeleteSeedDialogOpen.load(),
        "Missing UI message service still opened confirmation");

    Reset(true);
    allowOpen = false;
    OpenDeleteSeedDialog(&context, 0);
    Check(!DeleteSeedDialogOpen.load()
        && PendingDeleteSeedIndex.load() == static_cast<std::size_t>(-1),
        "Failed confirmation left a pending deletion");

    Reset(true);
    OpenDeleteSeedDialog(&context, 1);
    Check(events.empty(), "Stale seed index altered the UI");

    Reset(true);
    AddSeedDialogOpen.store(true);
    OpenDeleteSeedDialog(&context, 0);
    Check(events.empty(), "Delete prompt opened over Add Seed");

    std::cout << checks << " checks, " << failures << " failures\n";
    return failures == 0 ? 0 : 1;
}

}

int main() {
    return DeletePromptTests::Run();
}
