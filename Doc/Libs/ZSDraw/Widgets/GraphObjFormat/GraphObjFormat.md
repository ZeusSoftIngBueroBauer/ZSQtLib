@page _PAGE_Libs_ZSDraw_Widgets_GraphObjFormat Widgets/GraphObjFormat

This module provides widgets and a dialog to edit the visual formatting
(`ZS::Draw::CDrawSettings`, module `Common`) of one or several selected
graphical objects (module `Drawing/GraphObjs`).

# Classes and their relationship

- `ZS::Draw::CDlgFormatGraphObjs` – dialog hosting the format widget
  described below. Typically opened from the drawing view's context menu or
  toolbar when one or more graphical objects are selected.
- `ZS::Draw::CWdgtFormatGraphObjs` – container widget combining the following
  specialized formatting widgets into a single tabbed or stacked widget:
  - `ZS::Draw::CWdgtFormatGraphObjsGeometry` – edits the geometry (position,
    size) of the selected objects.
  - `ZS::Draw::CWdgtFormatGraphObjsLineStyle` – edits pen related properties
    (line color, width, style).
  - `ZS::Draw::CWdgtFormatGraphObjsFillStyle` – edits brush related
    properties (fill color, fill style).
  - `ZS::Draw::CWdgtFormatGraphObjsText` – edits the text content of text
    objects and labels.
  - `ZS::Draw::CWdgtFormatGraphObjsTextStyle` – edits font and text color.
  - `ZS::Draw::CWdgtFormatGraphObjsLabels` – edits which labels are attached
    to a graphical object.
  - `ZS::Draw::CWdgtFormatGraphObjsLabelVisibilities` – edits the visibility
    of the individual labels of a graphical object.

# Relationship to other modules

The widgets of this module read and modify the `CDrawSettings` and geometry
of the graphical objects selected in the drawing view (module
`Widgets/Drawing`) or tree view (module `Widgets/TreeView`), i.e. instances of
`CGraphObj` and its subclasses (module `Drawing/GraphObjs`).
