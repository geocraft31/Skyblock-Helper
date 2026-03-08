#include "Forge.h"
#include "Recipe.h"
#include "Table.h"
#include "Util.h"
#include <ftxui/component/component.hpp>
#include <ftxui/component/component_options.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/direction.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/dom/node.hpp>
#include <ftxui/screen/color.hpp>
#include <ftxui/screen/screen.hpp>
#include <functional>

Forge::Forge() {}

void Forge::render(function<void()> onReturn) {
  auto screen = ftxui::ScreenInteractive::FullscreenAlternateScreen();

  auto container = ftxui::Container::Vertical({});

  Table table;
  table.setHeaders({ftxui::text("Item name"), ftxui::text("Cost"),
                    ftxui::text("Profit"), ftxui::text("Money / Hour")});

  for (const auto &recipe : RecipeType::ForgeRecipeList) {
    table.addRow({
        ftxui::text(recipe.getName()),
        ftxui::text(formatDouble(recipe.getCost())) | ftxui::align_right,
        ftxui::text(formatDouble(recipe.getProfit())) | ftxui::align_right,
        ftxui::text(formatDouble(recipe.getMoneyHour())) | ftxui::align_right,
    });
  }

  auto renderer = ftxui::Renderer(container, [&] { return table.render(); });

  auto component = ftxui::CatchEvent(renderer, [&](ftxui::Event event) {
    if (event == ftxui::Event::Character('q') ||
        event == ftxui::Event::Escape) {
      screen.Exit();
      return true;
    } else if (event == ftxui::Event::Backspace) {
      screen.Exit();
      onReturn();
      return true;
    }
    return false;
  });

  screen.Loop(component);
}
