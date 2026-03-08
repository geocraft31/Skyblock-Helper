#include "Table.h"
#include <algorithm>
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
#include <vector>

TableComponent::TableComponent() {
  dataValues = {};
  headers = {};
  selectedHeader = 0;
}

void TableComponent::setHeaders(const vector<string> &values) {
  for (int i = 0; i < values.size(); i++) {
    const auto &field = values[i];
    HeaderCell cell = HeaderCell(field);
    headers.push_back(cell);
  }
  selectHeader(selectedHeader);
}

void TableComponent::addRow(const vector<string> &values) {
  this->dataValues.push_back(values);
}

void TableComponent::selectHeader(int index) {
  if (index == selectedHeader)
    return;
  selectedHeader = index;
  for (int i = 0; i < headers.size(); i++) {
    auto &cell = headers[i];
    if (cell.isSelected()) {
      cell.unselect();
    }
    if (i == selectedHeader) {
      cell.select();
    }
  }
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
      auto element = ftxui::text(cell);
      row.push_back(element);
    }
    tableData.push_back(row);
  }
  ftxui::Table table(tableData);
  return table.Render();
}

bool TableComponent::Focusable() const { return true; }

bool TableComponent::OnEvent(ftxui::Event event) {
  if (event == ftxui::Event::Character('l') ||
      event == ftxui::Event::ArrowRight || event == ftxui::Event::Tab) {
    selectedHeader = (selectedHeader + 1) % headers.size();
    selectHeader(selectedHeader);
    return true;
  } else if (event == ftxui::Event::Character('h') ||
             event == ftxui::Event::ArrowLeft ||
             event == ftxui::Event::TabReverse) {
    selectedHeader = selectedHeader - 1;
    if (selectedHeader < 0) {
      selectedHeader = headers.size() - 1;
    }
    selectHeader(selectedHeader);
    return true;
  }
  return false;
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
