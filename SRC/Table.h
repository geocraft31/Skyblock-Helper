#ifndef TABLE_H
#define TABLE_H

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
#include <functional>
#include <string>
#include <vector>

using namespace std;

class HeaderCell {
public:
  HeaderCell(const string &value);

  ftxui::Element element() const;
  void select();
  void unselect();
  bool isSelected() const;
  string value;

private:
  bool selected;
};

class TableComponent : public ftxui::ComponentBase {
public:
  TableComponent();

  void setHeaders(const vector<string> &values);
  void addRow(const vector<string> &values);

  ftxui::Component component();

  ftxui::Element OnRender() override;
  bool Focusable() const override;
  bool OnEvent(ftxui::Event event) override;

private:
  int selectedHeader;
  vector<vector<string>> dataValues;
  vector<HeaderCell> headers;

  bool reverseOrder;

  ftxui::Component tableComponent;

  bool onEvent(ftxui::Event event);

  void selectHeader();
  void sortTable();
};

#endif
