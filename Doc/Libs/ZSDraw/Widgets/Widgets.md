@page _PAGE_Libs_ZSDraw_Widgets Widgets

The `Widgets` module contains all Qt widgets and dialogs used to display and
edit a drawing (`ZS::Draw::CDrawingScene`, module `Drawing`) and its graphical
objects (module `Drawing/GraphObjs`).

- @subpage _PAGE_Libs_ZSDraw_Widgets_Drawing
- @subpage _PAGE_Libs_ZSDraw_Widgets_GraphObjFormat
- @subpage _PAGE_Libs_ZSDraw_Widgets_GraphObjs
- @subpage _PAGE_Libs_ZSDraw_Widgets_ObjFactories
- @subpage _PAGE_Libs_ZSDraw_Widgets_TreeView

# Overview

The sub modules build on each other: `Widgets/Drawing` provides the central
view and container widget of a drawing, `Widgets/TreeView` provides an
alternative, hierarchical view of the same drawing content, `Widgets/GraphObjs`
provides dialogs and widgets to inspect and edit the geometry and other
properties of individual graphical objects, `Widgets/GraphObjFormat` provides
widgets to change the visual formatting (pen, brush, text style) applied to
one or several selected graphical objects, and `Widgets/ObjFactories` provides
the model for a tool box listing the object types that can be created.
