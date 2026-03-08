#include "Table.h"
#include "Util.h"
#include <algorithm>
#include <exception>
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
#include <iostream>
#include <nlohmann/detail/exceptions.hpp>
#include <string>
#include <vector>

TableComponent::TableComponent() {
  dataValues = {};
  headers = {};
  selectedHeader = 0;
  reverseOrder = false;
}

void TableComponent::setHeaders(const vector<string> &values) {
  for (int i = 0; i < values.size(); i++) {
    const auto &field = values[i];
    HeaderCell cell = HeaderCell(field);
    headers.push_back(cell);
  }
  selectHeader();
}

void TableComponent::addRow(const vector<string> &values) {
  this->dataValues.push_back(values);
}

void TableComponent::selectHeader() {
  for (int i = 0; i < headers.size(); i++) {
    auto &cell = headers[i];
    if (cell.isSelected()) {
      cell.unselect();
    }
    if (i == selectedHeader) {
      cell.select();
    }
  }

  sortTable();
}

ftxui::Element TableComponent::OnRender() {
  cerr << "ON RENDER" << endl;
  using namespace ftxui;

  if (headers.empty() || dataValues.empty()) {
    return text("DEVUG: NOTHING");
  }

  vector<vector<ftxui::Element>> tableData;
  vector<ftxui::Element> headerRow;
  for (auto &h : headers) {
    headerRow.push_back(h.element());
  }

  tableData.push_back(headerRow);
  for (int i = 0; i < dataValues.size(); i++) {
    vector<ftxui::Element> row;
    for (auto &cell : dataValues[i]) {
      auto element = Element();
      try {
        element = text(formatDouble(stod(cell)));
      } catch (exception e) {
        element = text(cell);
      }
      row.push_back(element);
    }
    tableData.push_back(row);
  }
  ftxui::Table table(tableData);
  table.SelectAll().Decorate(
      ftxui::size(ftxui::WIDTH, ftxui::GREATER_THAN, 10));
  return table.Render();
}

bool TableComponent::Focusable() const { return true; }

bool TableComponent::OnEvent(ftxui::Event event) {
  if (event == ftxui::Event::Character('l') ||
      event == ftxui::Event::ArrowRight || event == ftxui::Event::Tab) {
    selectedHeader = (selectedHeader + 1) % headers.size();
    selectHeader();
    return true;
  } else if (event == ftxui::Event::Character('h') ||
             event == ftxui::Event::ArrowLeft ||
             event == ftxui::Event::TabReverse) {
    selectedHeader = selectedHeader - 1;
    if (selectedHeader < 0) {
      selectedHeader = headers.size() - 1;
    }
    selectHeader();
    return true;
  }

  if (event == ftxui::Event::Character('r')) {
    sortTable();
    reverseOrder = !reverseOrder;
  }
  return false;
}

void TableComponent::sortTable() {
  sort(dataValues.begin(), dataValues.end(),
       [&](const vector<string> &a, const vector<string> &b) {
         try {
           double valA = stod(a[selectedHeader]);
           double valB = stod(b[selectedHeader]);
           if (reverseOrder) {
             return valA > valB;
           }
           return valA < valB;
         } catch (exception e) {
           if (reverseOrder) {
             return a[selectedHeader] > b[selectedHeader];
           }
           return a[selectedHeader] < b[selectedHeader];
         }
       });
}

// HEADER_CELL

HeaderCell::HeaderCell(const string &value) {
  this->value = value;
  selected = false;
}

ftxui::Element HeaderCell::element() const {
  auto element = ftxui::text(value);
  if (isSelected()) {
    element |=
        ftxui::bgcolor(ftxui::Color::Blue) | ftxui::color(ftxui::Color::Red);
  }

  return element;
}

void HeaderCell::select() { this->selected = true; }

void HeaderCell::unselect() { this->selected = false; }

bool HeaderCell::isSelected() const { return this->selected; }
