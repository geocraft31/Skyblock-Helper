#include "HypixelApi.h"
#include "Recipe.h"
#include "Table.h"
#include "Util.h"
#include <ftxui/component/component.hpp>
#include <ftxui/component/component_base.hpp>
#include <ftxui/component/component_options.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/mouse.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/direction.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/dom/node.hpp>
#include <ftxui/dom/table.hpp>
#include <ftxui/screen/color.hpp>
#include <ftxui/screen/screen.hpp>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

const HypixelClient hypixel;

const string FORGE = "Forge";
const string FUSION = "Fusion";
const vector<string> MENU_OPTIONS = {
    FORGE,
    FUSION,
};

#include <ftxui/screen/string.hpp>

void mainMenu();

void displayForge() {
  auto screen = ftxui::ScreenInteractive::FullscreenAlternateScreen();

  auto tableComponent = ftxui::Make<TableComponent>();
  tableComponent->setHeaders({"Name", "Cost", "Profit", "Money / Hour"});
  for (auto recipe : RecipeType::ForgeRecipeList) {
    cerr << recipe.getName() << " : " << recipe.getMoneyHour() << endl;
    tableComponent->addRow({recipe.getName(), formatDouble(recipe.getCost()),
                            to_string(recipe.getProfit()),
                            to_string(recipe.getMoneyHour())});
  };

  auto container = ftxui::Container::Vertical({tableComponent});

  auto logic = ftxui::CatchEvent(container, [&](ftxui::Event event) {
    if (event == ftxui::Event::Character('q') ||
        event == ftxui::Event::Escape) {
      screen.Exit();
      return true;
    } else if (event == ftxui::Event::Backspace) {
      screen.Exit();
      mainMenu();
      return true;
    }
    return false;
  });

  auto layout =
      ftxui::Renderer(logic, [&] { return ftxui::vbox({logic->Render()}); });

  screen.Loop(layout);
}

void mainMenu() {
  auto screen = ftxui::ScreenInteractive::FullscreenAlternateScreen();

  vector<string> entries = MENU_OPTIONS;
  int selected = -1;

  ftxui::MenuOption option;
  option.on_enter = screen.ExitLoopClosure();
  auto menu = Menu(&entries, &selected, option);

  auto container = ftxui::Container::Vertical({menu});

  auto renderer = ftxui::Renderer(container, [&] {
    return ftxui::vbox({
        ftxui::text("Select one of the following options:") |
            ftxui::color(ftxui::Color::DarkCyan),
        menu->Render(),
    });
  });

  bool exit = false;

  auto component = ftxui::CatchEvent(renderer, [&](ftxui::Event event) {
    if (event == ftxui::Event::Character('q') ||
        event == ftxui::Event::Escape) {
      exit = true;
      screen.Exit();
      return true;
    }
    return false;
  });

  screen.Loop(component);

  if (exit)
    return;

  if (MENU_OPTIONS[selected] == FORGE) {
    displayForge();
  }
}

int main() { mainMenu(); }
