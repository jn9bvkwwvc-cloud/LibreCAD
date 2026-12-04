/*
**********************************************************************************
**
** This file was created for the LibreCAD project (librecad.org), a 2D CAD program.
**
** Copyright (C) 2015 ravas (github.com/r-a-v-a-s)
**
** This program is free software; you can redistribute it and/or
** modify it under the terms of the GNU General Public License
** as published by the Free Software Foundation; either version 2
** of the License, or (at your option) any later version.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
** GNU General Public License for more details.
**
** You should have received a copy of the GNU General Public License
** along with this program; if not, write to the Free Software
** Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
**
**********************************************************************************
*/

#include <QMenu>
#include <QFile>
#include <QMenuBar>
#include <QActionGroup>
#include <QDesktopServices>

#include "lc_actionfactory.h"
#include "lc_actiongroupmanager.h"
#include "lc_dockwidget.h"
#include "lc_layertreewidget.h"
#include "lc_widgetfactory.h"

#include "qc_applicationwindow.h"

#include "qg_actionhandler.h"
#include "qg_blockwidget.h"
#include "qg_commandwidget.h"
#include "qg_layerwidget.h"
#include "qg_librarywidget.h"
#include "qg_pentoolbar.h"
#include "qg_snaptoolbar.h"

#include "rs_debug.h"
#include "rs_settings.h"

namespace {
    // only enable the penpallet by settings
    bool usePenPallet() {
        auto guard= RS_SETTINGS->beginGroupGuard("/CustomToolbars");
        return RS_SETTINGS->readNumEntry("/UsePenPallet", 1) == 1;
    }
} // namespace

LC_WidgetFactory::LC_WidgetFactory(QC_ApplicationWindow* main_win,
                                   QMap<QString, QAction*>& action_map,
                                   LC_ActionGroupManager* agm)
    : QObject(nullptr)
    , main_window(main_win)
    , a_map(action_map)
    , ag_manager(agm)
{
    file_actions
		<< a_map["FileNew"]
		<< a_map["FileNewTemplate"]
		<< a_map["FileOpen"]
		<< a_map["FileSave"]
		<< a_map["FileSaveAs"]
		<< a_map["FileSaveAll"];
    line_actions
        << a_map["DrawLine"]
        << a_map["DrawLineAngle"]
        << a_map["DrawLineHorizontal"]
        << a_map["DrawLineVertical"]
        << a_map["DrawLineRectangle"]
        << a_map["DrawLineParallelThrough"]
        << a_map["DrawLineParallel"]
        << a_map["DrawLineBisector"]
        << a_map["DrawLineTangent1"]
        << a_map["DrawLineTangent2"]
        << a_map["DrawLineOrthTan"]
        << a_map["DrawLineOrthogonal"]
        << a_map["DrawLineRelAngle"]
        << a_map["DrawLinePolygonCenCor"]
        << a_map["DrawLinePolygonCenTan"]   //20161226 added by txmy
        << a_map["DrawLinePolygonCorCor"]
        << a_map["DrawStar"]
        << a_map["DrawPoint"]
        << a_map["DrawLinePoints"]
        << a_map["DrawLineRectangle1Point"]
        << a_map["DrawLineRectangle2Points"]
        << a_map["DrawLineRectangle3Points"]
        << a_map["DrawCross"]
        << a_map["DrawLineRel"]
        << a_map["DrawLineRelX"]
        << a_map["DrawLineRelY"]
        << a_map["DrawLineAngleRel"]
        << a_map["DrawLineOrthogonalRel"]
        << a_map["DrawLineFromPointToLine"]
        << a_map["DrawSliceDivideLine"]
        << a_map["DrawSliceDivideCircle"];


    circle_actions
            << a_map["DrawCircle"]
            << a_map["DrawCircle2P"]
            << a_map["DrawCircle2PR"]
            << a_map["DrawCircle3P"]
            << a_map["DrawCircleCR"]
            << a_map["DrawCircleTan2_1P"]
            << a_map["DrawCircleTan1_2P"]
            << a_map["DrawCircleTan2"]
            << a_map["DrawCircleTan3"]
            << a_map["DrawCircleInscribe"]
            << a_map["DrawCircleParallel"]
            << a_map["DrawCircleByArc"];

    curve_actions
            << a_map["DrawArc"]
            << a_map["DrawArc3P"]
            << a_map["DrawArcTangential"]
            << a_map["DrawHyperbolaFP"]
            << a_map["DrawParabola4Points"]
            << a_map["DrawParabolaFD"]
            << a_map["DrawSpline"]
            << a_map["DrawSplinePoints"]
            << a_map["DrawEllipseArcAxis"]
            << a_map["DrawLineFree"];

    ellipse_actions
            << a_map["DrawEllipseAxis"]
            << a_map["DrawEllipseFociPoint"]
            << a_map["DrawEllipse4Points"]
            << a_map["DrawEllipseCenter3Points"]
            << a_map["DrawEllipseInscribe"];

    polyline_actions
            << a_map["DrawPolyline"]
            << a_map["PolylineAdd"]
            << a_map["PolylineAppend"]
            << a_map["PolylineDel"]
            << a_map["PolylineDelBetween"]
            << a_map["PolylineTrim"]
            << a_map["PolylineEquidistant"]
            << a_map["PolylineSegment"];

    select_actions
            << a_map["DeselectAll"]
            << a_map["SelectAll"]
            << a_map["SelectSingle"]
            << a_map["SelectContour"]
            << a_map["SelectWindow"]
            << a_map["DeselectWindow"]
            << a_map["SelectIntersected"]
            << a_map["DeselectIntersected"]
            << a_map["SelectLayer"]
            << a_map["SelectInvert"];

    dimension_actions
            << a_map["DimAligned"]
            << a_map["DimLinear"]
            << a_map["DimLinearHor"]
            << a_map["DimLinearVer"]
            << a_map["DimRadial"]
            << a_map["DimDiametric"]
            << a_map["DimAngular"]
            << a_map["DimArc"]
            << a_map["DimLeader"]
            << a_map["DrawText"]
            << a_map["DrawMText"]
            << a_map["DrawHatch"]
            << a_map["DrawImage"];

    modify_actions
            << a_map["ModifyMove"]
            << a_map["ModifyDuplicate"]
            << a_map["ModifyRotate"]
            << a_map["ModifyScale"]
            << a_map["ModifyMirror"]
            << a_map["ModifyMoveRotate"]
            << a_map["ModifyRotate2"]
            << a_map["ModifyRevertDirection"]
            << a_map["ModifyTrim"]
            << a_map["ModifyTrim2"]
            << a_map["ModifyTrimAmount"]
            << a_map["ModifyLineJoin"]
            << a_map["ModifyBreakDivide"]
            << a_map["ModifyLineGap"]
            << a_map["ModifyOffset"]
            << a_map["ModifyBevel"]
            << a_map["ModifyRound"]
            << a_map["ModifyCut"]
            << a_map["ModifyStretch"]
            << a_map["ModifyEntity"]
            << a_map["ModifyAttributes"]
            << a_map["ModifyExplodeText"]
            << a_map["BlocksExplode"]
            << a_map["ModifyDeleteQuick"];

    order_actions
            << a_map["OrderTop"]
            << a_map["OrderBottom"]
            << a_map["OrderRaise"]
            << a_map["OrderLower"];

    info_actions
            << a_map["InfoDist"]
            << a_map["InfoDist2"]
            << a_map["InfoAngle"]
            << a_map["InfoTotalLength"]
            << a_map["InfoArea"];

    layer_actions
            << a_map["LayersDefreezeAll"]
            << a_map["LayersFreezeAll"]
            << a_map["LayersUnlockAll"]
            << a_map["LayersLockAll"]
            << a_map["LayersAdd"]
            << a_map["LayersRemove"]
            << a_map["LayersEdit"]
            << a_map["LayersToggleLock"]
            << a_map["LayersToggleView"]
            << a_map["LayersTogglePrint"]
            << a_map["LayersToggleConstruction"]
            << a_map["LayersExportSelected"]
            << a_map["LayersExportVisible"];

    block_actions
            << a_map["BlocksDefreezeAll"]
            << a_map["BlocksFreezeAll"]
            << a_map["BlocksToggleView"]
            << a_map["BlocksAdd"]
            << a_map["BlocksRemove"]
            << a_map["BlocksAttributes"]
            << a_map["BlocksInsert"]
            << a_map["BlocksEdit"]
            << a_map["BlocksSave"]
            << a_map["BlocksCreate"]
            << a_map["BlocksExplode"];

    pen_actions
        << a_map["PenSyncFromLayer"]
        << a_map["PenPick"]
        << a_map["PenPickResolved"]
        << a_map["PenApply"]
        << a_map["PenCopy"];

}


void LC_WidgetFactory::createLeftSidebar(int columns, int icon_size)
{
    LC_DockWidget* dock_line = new LC_DockWidget(main_window);
    dock_line->setObjectName("dock_line");
    dock_line->setWindowTitle(QC_ApplicationWindow::tr("Line"));
    dock_line->add_actions(line_actions, columns, icon_size);

    LC_DockWidget* dock_circle = new LC_DockWidget(main_window);
    dock_circle->setObjectName("dock_circle");
    dock_circle->setWindowTitle(QC_ApplicationWindow::tr("Circle"));
    dock_circle->add_actions(circle_actions, columns, icon_size);

    LC_DockWidget* dock_curve = new LC_DockWidget(main_window);
    dock_curve->setObjectName("dock_curve");
    dock_curve->setWindowTitle(QC_ApplicationWindow::tr("Curve"));
    dock_curve->add_actions(curve_actions, columns, icon_size);

    LC_DockWidget* dock_ellipse = new LC_DockWidget(main_window);
    dock_ellipse->setObjectName("dock_ellipse");
    dock_ellipse->setWindowTitle(QC_ApplicationWindow::tr("Ellipse"));
    dock_ellipse->add_actions(ellipse_actions, columns, icon_size);

    LC_DockWidget* dock_polyline = new LC_DockWidget(main_window);
    dock_polyline->setObjectName("dock_polyline");
    dock_polyline->setWindowTitle(QC_ApplicationWindow::tr("Polyline"));
    dock_polyline->add_actions(polyline_actions, columns, icon_size);

    LC_DockWidget* dock_select = new LC_DockWidget(main_window);
    dock_select->setObjectName("dock_select");
    dock_select->setWindowTitle(QC_ApplicationWindow::tr("Select"));
    dock_select->add_actions(select_actions, columns, icon_size);

    LC_DockWidget* dock_dimension = new LC_DockWidget(main_window);
    dock_dimension->setObjectName("dock_dimension");
    dock_dimension->setWindowTitle(QC_ApplicationWindow::tr("Dimension"));
    dock_dimension->add_actions(dimension_actions, columns, icon_size);

    LC_DockWidget* dock_modify = new LC_DockWidget(main_window);
    dock_modify->setObjectName("dock_modify");
    dock_modify->setWindowTitle(QC_ApplicationWindow::tr("Modify"));
    dock_modify->add_actions(modify_actions, columns, icon_size);

    LC_DockWidget* dock_info = new LC_DockWidget(main_window);
    dock_info->setObjectName("dock_info");
    dock_info->setWindowTitle(QC_ApplicationWindow::tr("Info"));
    dock_info->add_actions(info_actions, columns, icon_size);

    LC_DockWidget* dock_order = new LC_DockWidget(main_window);
    dock_order->setObjectName("dock_order");
    dock_order->setWindowTitle(QC_ApplicationWindow::tr("Order"));
    dock_order->add_actions(order_actions, columns, icon_size);

    main_window->addDockWidget(Qt::LeftDockWidgetArea, dock_line);
    main_window->tabifyDockWidget(dock_line, dock_polyline);
    dock_line->raise();
    main_window->addDockWidget(Qt::LeftDockWidgetArea, dock_circle);
    main_window->tabifyDockWidget(dock_circle, dock_curve);
    main_window->tabifyDockWidget(dock_curve, dock_ellipse);
    dock_circle->raise();
    main_window->addDockWidget(Qt::LeftDockWidgetArea, dock_dimension);
    main_window->tabifyDockWidget(dock_dimension, dock_info);
    main_window->tabifyDockWidget(dock_info, dock_select);
    dock_dimension->raise();
    main_window->addDockWidget(Qt::LeftDockWidgetArea, dock_modify);
    main_window->tabifyDockWidget(dock_modify, dock_order);

    dock_line->hide();
    dock_polyline->hide();
    dock_circle->hide();
    dock_curve->hide();
    dock_ellipse->hide();
    dock_dimension->hide();
    dock_info->hide();
    dock_modify->hide();
    dock_select->hide();
    dock_order->hide();
}

void LC_WidgetFactory::createRightSidebar(QG_ActionHandler* action_handler)
{
    QDockWidget* dock_pen_palette = nullptr;
    if (usePenPallet()) {
        dock_pen_palette = new QDockWidget(main_window);
        dock_pen_palette->setWindowTitle(QC_ApplicationWindow::tr("Pen Palette"));
        dock_pen_palette->setObjectName("pen_palette_dockwidget");
        dock_pen_palette->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Maximum);
        pen_palette = new LC_PenPaletteWidget("Layer", dock_pen_palette);
        pen_palette->setFocusPolicy(Qt::NoFocus);
        connect(pen_palette, SIGNAL(escape()), main_window, SLOT(slotFocus()));
        connect(main_window, SIGNAL(windowsChanged(bool)), pen_palette, SLOT(setEnabled(bool)));
        dock_pen_palette ->setWidget(pen_palette);
    }
    QDockWidget* dock_layer = new QDockWidget(main_window);
    dock_layer->setWindowTitle(QC_ApplicationWindow::tr("Layer List"));
    dock_layer->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Maximum);
    dock_layer->setObjectName("layer_dockwidget");
    layer_widget = new QG_LayerWidget(action_handler, dock_layer, "Layer");
    layer_widget->setFocusPolicy(Qt::NoFocus);
    connect(layer_widget, SIGNAL(escape()), main_window, SLOT(slotFocus()));
    connect(main_window, SIGNAL(windowsChanged(bool)), layer_widget, SLOT(setEnabled(bool)));
    dock_layer->setWidget(layer_widget);

    QDockWidget* dock_layer_tree = nullptr;
    if (usePenPallet()) {
        dock_layer_tree = new QDockWidget(main_window);
        dock_layer_tree->setWindowTitle(QC_ApplicationWindow::tr("Layer Tree"));
        dock_layer_tree->setObjectName("layer_tree_dockwidget");
        dock_layer_tree->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Maximum);
        layer_tree_widget = new LC_LayerTreeWidget(action_handler, dock_layer_tree, "Layer Tree");
        layer_tree_widget->setFocusPolicy(Qt::NoFocus);
        connect(layer_tree_widget, SIGNAL(escape()), main_window, SLOT(slotFocus()));
        connect(main_window, SIGNAL(windowsChanged(bool)), layer_tree_widget, SLOT(setEnabled(bool)));
        layer_tree_widget->setVisible(false);
        dock_layer_tree->setWidget(layer_tree_widget);
    }

    QDockWidget* dock_block = new QDockWidget(main_window);
    dock_block->setWindowTitle(QC_ApplicationWindow::tr("Block List"));
    dock_block->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Maximum);
    dock_block->setObjectName("block_dockwidget");
    block_widget = new QG_BlockWidget(action_handler, dock_block, "Block");
    block_widget->setFocusPolicy(Qt::NoFocus);
    connect(block_widget, SIGNAL(escape()), main_window, SLOT(slotFocus()));
    connect(main_window, SIGNAL(windowsChanged(bool)), block_widget, SLOT(setEnabled(bool)));
    dock_block->setWidget(block_widget);

    QDockWidget* dock_library = new QDockWidget(main_window);
    dock_library->setWindowTitle(tr("Library Browser"));
    dock_library->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Maximum);
    dock_library->setObjectName("library_dockwidget");
    library_widget = new QG_LibraryWidget(dock_library, "Library");
    library_widget->setActionHandler(action_handler);
    library_widget->setFocusPolicy(Qt::NoFocus);
    connect(library_widget, SIGNAL(escape()), main_window, SLOT(slotFocus()));
    connect(main_window, SIGNAL(windowsChanged(bool)),
            (QObject*) library_widget->getInsertButton(), SLOT(setEnabled(bool)));
    dock_library->setWidget(library_widget);
    dock_library->resize(240, 400);

    QDockWidget* dock_command = new QDockWidget(tr("Command line"), main_window);
    dock_command->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::MinimumExpanding);
    dock_command->setObjectName("command_dockwidget");
    command_widget = new QG_CommandWidget(dock_command, "Command");
    command_widget->setActionHandler(action_handler);
    command_widget->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::MinimumExpanding);
    connect(main_window, SIGNAL(windowsChanged(bool)), command_widget, SLOT(setEnabled(bool)));
    connect(command_widget->leCommand, SIGNAL(escape()), main_window, SLOT(setFocus()));
    dock_command->setWidget(command_widget);

    connect(dock_command, SIGNAL(dockLocationChanged(Qt::DockWidgetArea)),
            main_window, SLOT(modifyCommandTitleBar(Qt::DockWidgetArea)));

    main_window->setDockOptions(QMainWindow::AnimatedDocks
                                | QMainWindow::AllowTabbedDocks );

    main_window->addDockWidget(Qt::RightDockWidgetArea, dock_library);
    main_window->tabifyDockWidget(dock_library, dock_block);
    main_window->tabifyDockWidget(dock_block, dock_layer);
    if (dock_pen_palette != nullptr && dock_layer_tree != nullptr) {
        main_window->tabifyDockWidget(dock_layer, dock_pen_palette);
        main_window->tabifyDockWidget(dock_pen_palette, dock_layer_tree);
    }
    main_window->addDockWidget(Qt::BottomDockWidgetArea, dock_command);
    command_widget->getDockingAction()->setText(dock_command->isFloating() ? tr("Dock") : tr("Float"));
}

void LC_WidgetFactory::createStandardToolbars(QG_ActionHandler* action_handler)
{
    QSizePolicy toolBarPolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QToolBar* file_toolbar = new QToolBar(QC_ApplicationWindow::tr("File"), main_window);
    file_toolbar->setSizePolicy(toolBarPolicy);
    file_toolbar->setObjectName("file_toolbar");
    file_toolbar->addActions(file_actions);
    file_toolbar->addAction(a_map["FilePrint"]);
    file_toolbar->addAction(a_map["FilePrintPreview"]);

    QToolBar* edit_toolbar = new QToolBar(QC_ApplicationWindow::tr("Edit"), main_window);
    edit_toolbar->setSizePolicy(toolBarPolicy);
    edit_toolbar->setObjectName("edit_toolbar");
    edit_toolbar->addAction(a_map["EditKillAllActions"]);
    edit_toolbar->addSeparator();
    edit_toolbar->addAction(a_map["EditUndo"]);
    edit_toolbar->addAction(a_map["EditRedo"]);
    edit_toolbar->addSeparator();
    edit_toolbar->addAction(a_map["EditCut"]);
    edit_toolbar->addAction(a_map["EditCopy"]);
    edit_toolbar->addAction(a_map["EditPaste"]);

    QToolBar* order_toolbar = new QToolBar(QC_ApplicationWindow::tr("Order"), main_window);
    order_toolbar->setSizePolicy(toolBarPolicy);
    order_toolbar->setObjectName("order_toolbar");
    order_toolbar->addAction(a_map["OrderTop"]);
    order_toolbar->addAction(a_map["OrderBottom"]);
    order_toolbar->addAction(a_map["OrderRaise"]);
    order_toolbar->addAction(a_map["OrderLower"]);
    order_toolbar->hide();

    QToolBar* view_toolbar = new QToolBar(QC_ApplicationWindow::tr("View"), main_window);
    view_toolbar->setObjectName("view_toolbar");
    view_toolbar->setSizePolicy(toolBarPolicy);
    view_toolbar->addAction(a_map["ViewGrid"]);
    view_toolbar->addAction(a_map["ViewDraft"]);
    view_toolbar->addSeparator();
    view_toolbar->addAction(a_map["ZoomRedraw"]);
    view_toolbar->addAction(a_map["ZoomIn"]);
    view_toolbar->addAction(a_map["ZoomOut"]);
    view_toolbar->addAction(a_map["ZoomAuto"]);
    view_toolbar->addAction(a_map["ZoomPrevious"]);
    view_toolbar->addAction(a_map["ZoomWindow"]);
    view_toolbar->addAction(a_map["ZoomPan"]);

    snap_toolbar = new QG_SnapToolBar(main_window, action_handler, ag_manager);
    snap_toolbar->setWindowTitle(QC_ApplicationWindow::tr("Snap Selection"));
    snap_toolbar->setSizePolicy(toolBarPolicy);
    snap_toolbar->setObjectName("snap_toolbar" );
    action_handler->set_snap_toolbar(snap_toolbar);
    connect( main_window,  &QC_ApplicationWindow::signalEnableRelativeZeroSnaps,
             snap_toolbar, &QG_SnapToolBar::slotEnableRelativeZeroSnaps);

    pen_toolbar = new QG_PenToolBar(QC_ApplicationWindow::tr("Pen"), main_window);
    pen_toolbar->setSizePolicy(toolBarPolicy);
    pen_toolbar->setObjectName("pen_toolbar");
    pen_toolbar->addActions(pen_actions);

    options_toolbar = new QToolBar(QC_ApplicationWindow::tr("Tool Options"), main_window);
    options_toolbar->setSizePolicy(toolBarPolicy);
    options_toolbar->setObjectName("options_toolbar");

    // <[~ Dock Areas Toolbar ~]>

    QToolBar* dockareas_toolbar = new QToolBar(main_window);
    dockareas_toolbar->setWindowTitle(QC_ApplicationWindow::tr("Dock Areas"));
    dockareas_toolbar->setSizePolicy(toolBarPolicy);
    dockareas_toolbar->setObjectName("dockareas_toolbar");
    dockareas_toolbar->addAction(a_map["LeftDockAreaToggle"]);
    dockareas_toolbar->addAction(a_map["RightDockAreaToggle"]);
    dockareas_toolbar->addAction(a_map["TopDockAreaToggle"]);
    dockareas_toolbar->addAction(a_map["BottomDockAreaToggle"]);
    dockareas_toolbar->addAction(a_map["FloatingDockwidgetsToggle"]);

    // <[~ Creators ~]>

    auto creators_toolbar = new QToolBar(main_window);
    creators_toolbar->setWindowTitle(QObject::tr("Creators"));
    creators_toolbar->setObjectName("creators_toolbar");
    creators_toolbar->addAction(a_map["InvokeMenuCreator"]);
    creators_toolbar->addAction(a_map["InvokeToolbarCreator"]);

    // <[~ Toolbars Layout~]>

    main_window->addToolBar(Qt::TopToolBarArea, file_toolbar);
    main_window->addToolBar(Qt::TopToolBarArea, edit_toolbar);
    main_window->addToolBar(Qt::TopToolBarArea, view_toolbar);
    main_window->addToolBarBreak();
    main_window->addToolBar(Qt::TopToolBarArea, pen_toolbar);
    main_window->addToolBar(Qt::TopToolBarArea, options_toolbar);

    main_window->addToolBar(Qt::LeftToolBarArea, order_toolbar);

    main_window->addToolBar(Qt::BottomToolBarArea, snap_toolbar);
    main_window->addToolBar(Qt::BottomToolBarArea, dockareas_toolbar);
    main_window->addToolBar(Qt::BottomToolBarArea, creators_toolbar);
}

void LC_WidgetFactory::createCADToolbars()
{
    QSizePolicy toolBarPolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QToolBar* line_toolbar = new QToolBar(QC_ApplicationWindow::tr("Line"), main_window);
    line_toolbar->setSizePolicy(toolBarPolicy);
    line_toolbar->setObjectName("line_toolbar");
    line_toolbar->addActions(line_actions);
    line_toolbar->hide();

    QToolBar* circle_toolbar = new QToolBar(QC_ApplicationWindow::tr("Circle"), main_window);
    circle_toolbar->setSizePolicy(toolBarPolicy);
    circle_toolbar->setObjectName ("circle_toolbar");
    circle_toolbar->addActions(circle_actions);
    circle_toolbar->hide();

    QToolBar* curve_toolbar = new QToolBar(QC_ApplicationWindow::tr("Curve"), main_window);
    curve_toolbar->setSizePolicy(toolBarPolicy);
    curve_toolbar->setObjectName("curve_toolbar");
    curve_toolbar->addActions(curve_actions);
    curve_toolbar->hide();

    QToolBar* ellipse_toolbar = new QToolBar(QC_ApplicationWindow::tr("Ellipse"), main_window);
    ellipse_toolbar->setSizePolicy(toolBarPolicy);
    ellipse_toolbar->setObjectName("ellipse_toolbar");
    ellipse_toolbar->addActions(ellipse_actions);
    ellipse_toolbar->hide();

    QToolBar* polyline_toolbar = new QToolBar(QC_ApplicationWindow::tr("Polyline"), main_window);
    polyline_toolbar->setSizePolicy(toolBarPolicy);
    polyline_toolbar->setObjectName("polyline_toolbar");
    polyline_toolbar->addActions(polyline_actions);
    polyline_toolbar->hide();

    QToolBar* select_toolbar = new QToolBar(QC_ApplicationWindow::tr("Select"), main_window);
    select_toolbar->setSizePolicy(toolBarPolicy);
    select_toolbar->setObjectName("select_toolbar");
    select_toolbar->addActions(select_actions);
    select_toolbar->hide();

    QToolBar* dimension_toolbar = new QToolBar(QC_ApplicationWindow::tr("Dimension"), main_window);
    dimension_toolbar->setSizePolicy(toolBarPolicy);
    dimension_toolbar->setObjectName("dimension_toolbar");
    dimension_toolbar->addActions(dimension_actions);
    dimension_toolbar->hide();

    QToolBar* modify_toolbar = new QToolBar(QC_ApplicationWindow::tr("Modify"), main_window);
    modify_toolbar->setSizePolicy(toolBarPolicy);
    modify_toolbar->setObjectName("modify_toolbar");
    modify_toolbar->addActions(modify_actions);
    modify_toolbar->hide();

    QToolBar* info_toolbar = new QToolBar(QC_ApplicationWindow::tr("Info"), main_window);
    info_toolbar->setSizePolicy(toolBarPolicy);
    info_toolbar->setObjectName("info_toolbar");
    info_toolbar->addActions(info_actions);
    info_toolbar->hide();

    main_window->addToolBar(Qt::BottomToolBarArea, line_toolbar);
    main_window->addToolBar(Qt::BottomToolBarArea, circle_toolbar);
    main_window->addToolBar(Qt::BottomToolBarArea, curve_toolbar);
    main_window->addToolBar(Qt::BottomToolBarArea, ellipse_toolbar);
    main_window->addToolBar(Qt::BottomToolBarArea, polyline_toolbar);
    main_window->addToolBar(Qt::BottomToolBarArea, dimension_toolbar);
    main_window->addToolBar(Qt::BottomToolBarArea, modify_toolbar);
    main_window->addToolBar(Qt::BottomToolBarArea, info_toolbar);
    main_window->addToolBar(Qt::BottomToolBarArea, select_toolbar);
}

QToolBar* LC_WidgetFactory::createCategoriesToolbar()
{
    QSizePolicy toolBarPolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QToolBar* categories_toolbar = new QToolBar(QC_ApplicationWindow::tr("Categories"), main_window);
    categories_toolbar->setSizePolicy(toolBarPolicy);
    categories_toolbar->setObjectName("categories_toolbar");

    QToolButton* tool_button;

    tool_button = new QToolButton;
    tool_button->setPopupMode(QToolButton::InstantPopup);
    tool_button->setIcon(QIcon(":/icons/line.svg"));
    tool_button->setToolTip(tr("Lines"));
    categories_toolbar->addWidget(tool_button);
    tool_button->addActions(line_actions);

    tool_button = new QToolButton;
    tool_button->setPopupMode(QToolButton::InstantPopup);
    tool_button->setIcon(QIcon(":/icons/circle.svg"));
    tool_button->setToolTip(tr("Circles"));
    categories_toolbar->addWidget(tool_button);
    tool_button->addActions(circle_actions);

    tool_button = new QToolButton;
    tool_button->setPopupMode(QToolButton::InstantPopup);
    tool_button->setIcon(QIcon(":/icons/line_freehand.svg"));
    tool_button->setToolTip(tr("Freehand"));
    categories_toolbar->addWidget(tool_button);
    tool_button->addActions(curve_actions);

    tool_button = new QToolButton;
    tool_button->setPopupMode(QToolButton::InstantPopup);
    tool_button->setIcon(QIcon(":/icons/ellipses.svg"));
    tool_button->setToolTip(tr("Ellipses"));
    categories_toolbar->addWidget(tool_button);
    tool_button->addActions(ellipse_actions);

    tool_button = new QToolButton;
    tool_button->setPopupMode(QToolButton::InstantPopup);
    tool_button->setIcon(QIcon(":/icons/polylines.svg"));
    tool_button->setToolTip(tr("PolyLines"));
    categories_toolbar->addWidget(tool_button);
    tool_button->addActions(polyline_actions);

    tool_button = new QToolButton;
    tool_button->setPopupMode(QToolButton::InstantPopup);
    tool_button->setIcon(QIcon(":/icons/select.svg"));
    tool_button->setToolTip(tr("Select"));
    categories_toolbar->addWidget(tool_button);
    tool_button->addActions(select_actions);

    tool_button = new QToolButton;
    tool_button->setPopupMode(QToolButton::InstantPopup);
    tool_button->setIcon(QIcon(":/icons/dim_horizontal.svg"));
    tool_button->setToolTip(tr("Dimensions"));
    categories_toolbar->addWidget(tool_button);
    tool_button->addActions(dimension_actions);

    tool_button = new QToolButton;
    tool_button->setPopupMode(QToolButton::InstantPopup);
    tool_button->setIcon(QIcon(":/icons/move_rotate.svg"));
    tool_button->setToolTip(tr("Modify"));
    categories_toolbar->addWidget(tool_button);
    tool_button->addActions(modify_actions);

    tool_button = new QToolButton;
    tool_button->setPopupMode(QToolButton::InstantPopup);
    tool_button->setIcon(QIcon(":/icons/measure.svg"));
    tool_button->setToolTip(tr("Measure"));
    categories_toolbar->addWidget(tool_button);
    tool_button->addActions(info_actions);

    tool_button = new QToolButton;
    tool_button->setPopupMode(QToolButton::InstantPopup);
    tool_button->setIcon(QIcon(":/icons/order.svg"));
    categories_toolbar->addWidget(tool_button);
    tool_button->addActions(order_actions);

    main_window->addToolBar(Qt::LeftToolBarArea, categories_toolbar);

    return categories_toolbar;
}

void LC_WidgetFactory::createMenus(QMenuBar* menu_bar)
{
    QMenu* sub_menu;
    // <[~ File ~]>

    file_menu = new QMenu(QC_ApplicationWindow::tr("&File"), menu_bar);
    file_menu->setObjectName("File");
    file_menu->setTearOffEnabled(true);
	file_menu->addAction(a_map["FileNew"]);
	file_menu->addAction(a_map["FileNewTemplate"]);
	file_menu->addAction(a_map["FileOpen"]);
	file_menu->addSeparator();
	file_menu->addAction(a_map["FileSave"]);
	file_menu->addAction(a_map["FileSaveAs"]);
	file_menu->addAction(a_map["FileSaveAll"]);
	file_menu->addSeparator();
    sub_menu = file_menu->addMenu(QIcon(":/icons/import.svg"), QC_ApplicationWindow::tr("Import"));
    sub_menu->setObjectName("Import");
    sub_menu->addAction(a_map["DrawImage"]);
    sub_menu->addAction(a_map["BlocksImport"]);
    sub_menu = file_menu->addMenu(QIcon(":/icons/export.svg"), QC_ApplicationWindow::tr("Export"));
    sub_menu->setObjectName("Export");
    sub_menu->addAction(a_map["FileExportMakerCam"]);
    sub_menu->addAction(a_map["FilePrintPDF"]);
    sub_menu->addAction(a_map["FileExport"]);
    file_menu->addSeparator();
    file_menu->addAction(a_map["FilePrint"]);
    file_menu->addAction(a_map["FilePrintPreview"]);
    file_menu->addSeparator();
    file_menu->addAction(a_map["FileClose"]);
	file_menu->addAction(a_map["FileCloseAll"]);
    file_menu->addAction(a_map["FileQuit"]);
    file_menu->addSeparator();

    // <[~ Options ~]>

    QMenu* settings_menu = new QMenu(QC_ApplicationWindow::tr("&Options"), menu_bar);
    settings_menu->setObjectName("options_menu");
    settings_menu->setTearOffEnabled(true);
    settings_menu->addAction(a_map["OptionsGeneral"]);
    settings_menu->addAction(a_map["OptionsDrawing"]);
    settings_menu->addAction(a_map["WidgetOptions"]);
    settings_menu->addAction(a_map["DeviceOptions"]);
    settings_menu->addAction(a_map["ReloadStyleSheet"]);

    // <[~ Edit ~]>

    QMenu* edit_menu = new QMenu(QC_ApplicationWindow::tr("&Edit"), menu_bar);
    edit_menu->setObjectName("Edit");
    edit_menu->setTearOffEnabled(true);
    edit_menu->addAction(a_map["EditKillAllActions"]);
    edit_menu->addSeparator();
    edit_menu->addAction(a_map["EditUndo"]);
    edit_menu->addAction(a_map["EditRedo"]);
    edit_menu->addSeparator();
    edit_menu->addAction(a_map["EditCut"]);
    edit_menu->addAction(a_map["EditCopy"]);
    edit_menu->addAction(a_map["EditPaste"]);
    edit_menu->addAction(a_map["ModifyDeleteQuick"]);

    // <[~ Plugins ~]>

    QMenu* plugins_menu = new QMenu(QC_ApplicationWindow::tr("Pl&ugins"), menu_bar);
    plugins_menu->setObjectName("plugins_menu");
    plugins_menu->setTearOffEnabled(true);

    // <[~ View ~]>

    QMenu* view_menu = new QMenu(QC_ApplicationWindow::tr("&View"), menu_bar);
    view_menu->setObjectName("view_menu");
    view_menu->setTearOffEnabled(true);
    view_menu->addAction(a_map["Fullscreen"]);
    view_menu->addAction(a_map["ViewStatusBar"]);
    view_menu->addAction(a_map["ViewGrid"]);
    view_menu->addAction(a_map["ViewDraft"]);
    view_menu->addSeparator();
    view_menu->addAction(a_map["ZoomRedraw"]);
    view_menu->addAction(a_map["ZoomIn"]);
    view_menu->addAction(a_map["ZoomOut"]);
    view_menu->addAction(a_map["ZoomAuto"]);
    view_menu->addAction(a_map["ZoomPrevious"]);
    view_menu->addAction(a_map["ZoomWindow"]);
    view_menu->addAction(a_map["ZoomPan"]);

    // <[~ Tools ~]>

    QMenu* tools_menu = new QMenu(QC_ApplicationWindow::tr("&Tools"), menu_bar);
    tools_menu->setObjectName("tools_menu");
    tools_menu->setTearOffEnabled(true);

    // <[~ Lines ~]>

    sub_menu = tools_menu->addMenu(QC_ApplicationWindow::tr("&Line"));
    sub_menu->setIcon(QIcon(":/icons/line.svg"));
    sub_menu->setObjectName("Line");
    sub_menu->addActions(line_actions);

    // <[~ Circles ~]>

    sub_menu = tools_menu->addMenu(QC_ApplicationWindow::tr("&Circle"));
    sub_menu->setIcon(QIcon(":/icons/circle.svg"));
    sub_menu->setObjectName("Circle");
    sub_menu->addActions(circle_actions);

    // <[~ Curves ~]>

    sub_menu = tools_menu->addMenu(QC_ApplicationWindow::tr("&Curve"));
    sub_menu->setIcon(QIcon(":/icons/line_freehand.svg"));
    sub_menu->setObjectName("Curve");
    sub_menu->addActions(curve_actions);

    // <[~ Ellipses ~]>

    sub_menu = tools_menu->addMenu(QC_ApplicationWindow::tr("&Ellipse"));
    sub_menu->setIcon(QIcon(":/icons/ellipses.svg"));
    sub_menu->setObjectName("Ellipse");
    sub_menu->addActions(ellipse_actions);

    // <[~ Polylines ~]>

    sub_menu = tools_menu->addMenu(QC_ApplicationWindow::tr("&Polyline"));
    sub_menu->setIcon(QIcon(":/icons/polylines_polyline.svg"));
    sub_menu->setObjectName("Polyline");
    sub_menu->addActions(polyline_actions);

    // <[~ Select ~]>

    QMenu* select_menu = tools_menu->addMenu(QC_ApplicationWindow::tr("&Select"));
    select_menu->setIcon(QIcon(":/icons/select.svg"));
    select_menu->setObjectName("Select");
    select_menu->setTearOffEnabled(true);
    select_menu->addActions(select_actions);

    // <[~ Dimension ~]>

    QMenu* dimension_menu = tools_menu->addMenu(QC_ApplicationWindow::tr("Dime&nsion"));
    dimension_menu->setIcon(QIcon(":/icons/dim_horizontal.svg"));
    dimension_menu->setObjectName("dimension_menu");
    dimension_menu->setTearOffEnabled(true);
    dimension_menu->addActions(dimension_actions);

    // <[~ Modify ~]>

    QMenu* modify_menu = tools_menu->addMenu(QC_ApplicationWindow::tr("&Modify"));
    modify_menu->setIcon(QIcon(":/icons/move_rotate.svg"));
    modify_menu->setObjectName("Modify");
    modify_menu->setTearOffEnabled(true);
//    modify_menu->addMenu(order_menu);
    modify_menu->addActions(modify_actions);

    // <[~ Info ~]>

    QMenu* info_menu = tools_menu->addMenu(QC_ApplicationWindow::tr("&Info"));
    info_menu->setIcon(QIcon(":/icons/measure.svg"));
    info_menu->setObjectName("Info");
    info_menu->setTearOffEnabled(true);
    info_menu->addActions(info_actions);

    // <[~ Order ~]>

//    QMenu* order_menu = new QMenu(QC_ApplicationWindow::tr("&Order"), menu_bar);
    QMenu* order_menu = tools_menu->addMenu(QC_ApplicationWindow::tr("&Order"));
    order_menu->setIcon(QIcon(":/icons/order.svg"));
    order_menu->setObjectName("order_menu");
    order_menu->setTearOffEnabled(true);
//    order_menu->addAction(a_map["OrderTop"]);
//    order_menu->addAction(a_map["OrderBottom"]);
//    order_menu->addAction(a_map["OrderRaise"]);
//    order_menu->addAction(a_map["OrderLower"]);
    order_menu->addActions(order_actions);

//    tools_menu->addAction(a_map["DrawMText"]);
//    tools_menu->addAction(a_map["DrawText"]);
//    tools_menu->addAction(a_map["DrawHatch"]);
//    tools_menu->addAction(a_map["DrawPoint"]);

    // <[~ Layer ~]>

//    QMenu* layer_menu = new QMenu(QC_ApplicationWindow::tr("&Layer"), menu_bar);
//    layer_menu->setObjectName("layer_menu");
//    layer_menu->setTearOffEnabled(true);
//    layer_menu->addActions(layer_actions);

    // <[~ Block ~]>

//    QMenu* block_menu = new QMenu(QC_ApplicationWindow::tr("&Block"), menu_bar);
//    block_menu->setObjectName("block_menu");
//    block_menu->setTearOffEnabled(true);
//    block_menu->addActions(block_actions);

    // <[~ Snapping ~]>

//    QMenu* snap_menu = new QMenu(QC_ApplicationWindow::tr("Sna&p"), menu_bar);
//    snap_menu->setObjectName("snap_menu");
//    snap_menu->setTearOffEnabled(true);
//    // QToolBar* snap_tb = main_window->findChild<QToolBar*>("snap_toolbar");
//    snap_menu->addActions(snap_toolbar->actions());

    // <[~ Drawings ~]>

    windows_menu = new QMenu(QC_ApplicationWindow::tr("&Drawings"), menu_bar);
    windows_menu->setObjectName("drawings_menu");
    windows_menu->setTearOffEnabled(true);
    windows_menu->addAction(a_map["Fullscreen"]); // temp way to show this menu on OS X

    connect(windows_menu, SIGNAL(aboutToShow()),
            main_window, SLOT(slotWindowsMenuAboutToShow()));

    // <[~ Help ~]>

    QMenu* help_menu = new QMenu(QC_ApplicationWindow::tr("&Help"), menu_bar);
    help_menu->setObjectName("Help");
    help_menu->setTearOffEnabled(true);

    QAction* online_wiki    = new QAction( QC_ApplicationWindow::tr( "&Wiki"), main_window);
    QAction* online_manual  = new QAction( QC_ApplicationWindow::tr( "User's &Manual"), main_window);
    QAction* online_commands= new QAction( QC_ApplicationWindow::tr( "&Commands"), main_window);
    QAction* online_styles  = new QAction( QC_ApplicationWindow::tr( "&Style Sheets"), main_window);
    QAction* online_widgets = new QAction( QC_ApplicationWindow::tr( "Wid&gets"), main_window);
    QAction* online_forum   = new QAction( QC_ApplicationWindow::tr( "&Forum"), main_window);
    QAction* online_chat    = new QAction( QC_ApplicationWindow::tr( "Zulip &Chat"), main_window);
    QAction* online_release = new QAction( QC_ApplicationWindow::tr( "&Release Information"), main_window);
    connect(online_wiki, &QAction::triggered, main_window, [=](){
        QDesktopServices::openUrl( QUrl( "https://dokuwiki.librecad.org/"));
    });
    connect(online_manual, &QAction::triggered, main_window, [=](){
        QDesktopServices::openUrl( QUrl( "https://librecad.readthedocs.io/"));
    });
    connect(online_commands, &QAction::triggered, main_window, [=](){
        QDesktopServices::openUrl( QUrl( "https://librecad.readthedocs.io/en/latest/ref/tools.html"));
    });
    connect(online_styles, &QAction::triggered, main_window, [=](){
        QDesktopServices::openUrl( QUrl( "https://librecad.readthedocs.io/en/latest/ref/customize.html#style-sheets"));
    });
    connect(online_widgets, &QAction::triggered, main_window, [=](){
        QDesktopServices::openUrl( QUrl( "https://librecad.readthedocs.io/en/latest/ref/menu.html#widgets"));
    });
    connect(online_forum, &QAction::triggered, main_window, [=](){
        QDesktopServices::openUrl( QUrl( "https://forum.librecad.org/"));
    });
    connect(online_chat, &QAction::triggered, main_window, [=](){
        QDesktopServices::openUrl( QUrl( "https://librecad.zulipchat.com/"));
    });
    connect(online_release, &QAction::triggered, main_window, [=](){
        QDesktopServices::openUrl( QUrl( "https://github.com/LibreCAD/LibreCAD/releases"));
    });

    QMenu* online_menu = help_menu->addMenu( QC_ApplicationWindow::tr( "On&line"));
    online_menu->setObjectName("online_menu");
    online_menu->setTearOffEnabled(true);
    online_menu->addAction( online_wiki);
    online_menu->addAction( online_manual);
    online_menu->addAction( online_commands);
    online_menu->addAction( online_styles);
    online_menu->addAction( online_widgets);
    online_menu->addAction( online_forum);
    online_menu->addAction( online_chat);
    online_menu->addAction( online_release);

    help_menu->addSeparator();

    QAction* help_about = new QAction(QIcon(":/main/librecad.png"), QC_ApplicationWindow::tr("About"), main_window);
    connect(help_about, SIGNAL(triggered()), main_window, SLOT(showAboutWindow()));
    help_menu->addAction(help_about);

    QAction* license = new QAction(QObject::tr("License"), main_window);
    connect(license, SIGNAL(triggered()), main_window, SLOT(invokeLicenseWindow()));
    help_menu->addAction(license);

    QAction* donate = new QAction( QC_ApplicationWindow::tr( "&Donate"), main_window);
    connect(donate, &QAction::triggered, main_window, [=](){
        QDesktopServices::openUrl( QUrl( "https://librecad.org/donate.html"));
    });
    help_menu->addAction(donate);

    // <[~ Widgets Menu ~]>

    QMenu* widgets_menu = new QMenu("Widgets", menu_bar);
    widgets_menu->setTearOffEnabled(true);

    // <[~ Dock Areas Menu ~]>

    QMenu* dockareas_menu = new QMenu("Dock Areas", widgets_menu);

    dockareas_menu->addAction(a_map["LeftDockAreaToggle"]);
    dockareas_menu->addAction(a_map["RightDockAreaToggle"]);
    dockareas_menu->addAction(a_map["TopDockAreaToggle"]);
    dockareas_menu->addAction(a_map["BottomDockAreaToggle"]);
    dockareas_menu->addAction(a_map["FloatingDockwidgetsToggle"]);

    // <[~ Dock Widgets Menu ~]>

    QMenu* dockwidgets_menu = new QMenu(QC_ApplicationWindow::tr("Dock Wid&gets"), widgets_menu);
    dockwidgets_menu->setObjectName("dockwidgets_menu");
    dockwidgets_menu->setTearOffEnabled(true);

    dockwidgets_menu->addSeparator();

    QList<QDockWidget*> dockwidgets = main_window->findChildren<QDockWidget*>();

    main_window->sortWidgetsByTitle(dockwidgets);

    foreach (QDockWidget* dw, dockwidgets)
    {
        if (main_window->dockWidgetArea(dw) == Qt::RightDockWidgetArea)
            dockwidgets_menu->addAction(dw->toggleViewAction());
    }
    dockwidgets_menu->addAction(a_map["RedockWidgets"]);

    dockwidgets_menu->addSeparator();

    foreach (QDockWidget* dw, dockwidgets)
    {
        if (main_window->dockWidgetArea(dw) == Qt::LeftDockWidgetArea)
            dockwidgets_menu->addAction(dw->toggleViewAction());
    }

    // <[~ Toolbars Menu ~]>

    QMenu* toolbars_menu = new QMenu(QC_ApplicationWindow::tr("&Toolbars"), widgets_menu);
    toolbars_menu->setObjectName("toolbars_menu");
    toolbars_menu->setTearOffEnabled(true);

    QList<QToolBar*> toolbars = main_window->findChildren<QToolBar*>();

    main_window->sortWidgetsByTitle(toolbars);

    foreach (QToolBar* tb, toolbars)
    {
        toolbars_menu->addAction(tb->toggleViewAction());
    }

    widgets_menu->addMenu(dockareas_menu);
    widgets_menu->addMenu(dockwidgets_menu);
    widgets_menu->addMenu(toolbars_menu);
    widgets_menu->addAction(a_map["InvokeMenuCreator"]);
    widgets_menu->addAction(a_map["InvokeToolbarCreator"]);

    // <[~ MenuBar Layout : AutoCAD ~]>

    auto FR = [](const char* s) { return QString::fromUtf8(s); };
    auto act = [this](const char* key, const QString& text) -> QAction* {
        QAction* a = a_map.value(QString::fromLatin1(key), nullptr);
        if (a && !text.isEmpty()) a->setText(text);
        return a;
    };
    auto add = [&](QMenu* m, const char* key, const char* text) {
        if (QAction* a = act(key, FR(text))) m->addAction(a);
    };
    auto dockToggle = [this](const char* name, const QString& text) -> QAction* {
        auto* dw = main_window->findChild<QDockWidget*>(QString::fromLatin1(name));
        if (!dw) return nullptr;
        QAction* a = dw->toggleViewAction();
        a->setText(text);
        return a;
    };

    // Fichier
    file_menu->clear();
    file_menu->setTitle(FR("&Fichier"));
    add(file_menu, "FileNew", "Nouveau");
    add(file_menu, "FileNewTemplate", "Nouveau à partir d'un gabarit...");
    add(file_menu, "FileOpen", "Ouvrir...");
    add(file_menu, "FileClose", "Fermer");
    add(file_menu, "FileCloseAll", "Fermer tout");
    file_menu->addSeparator();
    add(file_menu, "FileSave", "Enregistrer");
    add(file_menu, "FileSaveAs", "Enregistrer sous...");
    add(file_menu, "FileSaveAll", "Enregistrer tout");
    sub_menu = file_menu->addMenu(QIcon(":/icons/export.svg"), FR("Exporter"));
    sub_menu->setObjectName("Export");
    add(sub_menu, "FilePrintPDF", "Exporter en PDF...");
    add(sub_menu, "FileExport", "Exporter en image (PNG, JPG, SVG...)...");
    add(sub_menu, "FileExportMakerCam", "Exporter en SVG pour la découpe (CAM)...");
    sub_menu = file_menu->addMenu(QIcon(":/icons/import.svg"), FR("Importer"));
    sub_menu->setObjectName("Import");
    add(sub_menu, "DrawImage", "Image raster...");
    add(sub_menu, "BlocksImport", "Bloc depuis un fichier...");
    file_menu->addSeparator();
    add(file_menu, "FilePrintPreview", "Mise en page et aperçu du tracé");
    add(file_menu, "FilePrint", "Tracer...");
    file_menu->addSeparator();
    add(file_menu, "FileQuit", "Quitter");
    file_menu->addSeparator();

    // Edition
    edit_menu->clear();
    edit_menu->setTitle(FR("&Edition"));
    add(edit_menu, "EditUndo", "Annuler");
    add(edit_menu, "EditRedo", "Rétablir");
    edit_menu->addSeparator();
    add(edit_menu, "EditCut", "Couper");
    add(edit_menu, "EditCopy", "Copier");
    add(edit_menu, "EditPaste", "Coller");
    add(edit_menu, "ModifyDeleteQuick", "Supprimer la sélection");
    edit_menu->addSeparator();
    add(edit_menu, "SelectAll", "Sélectionner tout");
    add(edit_menu, "DeselectAll", "Désélectionner tout");
    add(edit_menu, "SelectInvert", "Inverser la sélection");
    select_menu->setTitle(FR("Outils de sélection"));
    edit_menu->addMenu(select_menu);
    edit_menu->addSeparator();
    add(edit_menu, "EditKillAllActions", "Interrompre la commande (Échap)");

    // Affichage
    view_menu->clear();
    view_menu->setTitle(FR("&Affichage"));
    add(view_menu, "ZoomRedraw", "Redessiner");
    sub_menu = view_menu->addMenu(QIcon(":/icons/zoom_in.svg"), FR("Zoom"));
    add(sub_menu, "ZoomWindow", "Fenêtre");
    add(sub_menu, "ZoomPrevious", "Précédent");
    add(sub_menu, "ZoomAuto", "Étendu");
    sub_menu->addSeparator();
    add(sub_menu, "ZoomIn", "Avant");
    add(sub_menu, "ZoomOut", "Arrière");
    add(view_menu, "ZoomPan", "Panoramique");
    view_menu->addSeparator();
    add(view_menu, "ViewGrid", "Grille");
    add(view_menu, "ViewDraft", "Mode brouillon");
    view_menu->addSeparator();
    if (QAction* a = dockToggle("command_dockwidget", FR("Ligne de commande"))) {
        a->setShortcut(QKeySequence("Ctrl+9"));
        view_menu->addAction(a);
    }
    dockwidgets_menu->setTitle(FR("Palettes"));
    view_menu->addMenu(dockwidgets_menu);
    toolbars_menu->setTitle(FR("Barres d'outils"));
    view_menu->addMenu(toolbars_menu);
    dockareas_menu->setTitle(FR("Zones d'ancrage"));
    view_menu->addMenu(dockareas_menu);
    add(view_menu, "RedockWidgets", "Réancrer les palettes");
    view_menu->addSeparator();
    add(view_menu, "ViewStatusBar", "Barre d'état");
    add(view_menu, "Fullscreen", "Plein écran");

    // Insertion
    QMenu* insert_menu = new QMenu(FR("&Insertion"), menu_bar);
    insert_menu->setObjectName("insert_menu");
    add(insert_menu, "BlocksInsert", "Bloc...");
    add(insert_menu, "BlocksImport", "Bloc depuis un fichier...");
    add(insert_menu, "DrawImage", "Image raster...");
    insert_menu->addSeparator();
    if (QAction* a = dockToggle("library_dockwidget", FR("Bibliothèque de blocs")))
        insert_menu->addAction(a);
    if (QAction* a = dockToggle("block_dockwidget", FR("Liste des blocs")))
        insert_menu->addAction(a);

    // Format
    QMenu* format_menu = new QMenu(FR("F&ormat"), menu_bar);
    format_menu->setObjectName("format_menu");
    if (QAction* a = dockToggle("layer_tree_dockwidget", FR("Gestionnaire des propriétés des calques")))
        format_menu->addAction(a);
    else if (QAction* a2 = dockToggle("layer_dockwidget", FR("Gestionnaire des propriétés des calques")))
        format_menu->addAction(a2);
    sub_menu = format_menu->addMenu(QIcon(":/icons/layer_add.svg"), FR("Outils de calque"));
    add(sub_menu, "LayersAdd", "Nouveau calque...");
    add(sub_menu, "LayersEdit", "Propriétés du calque...");
    add(sub_menu, "LayersRemove", "Supprimer le calque");
    sub_menu->addSeparator();
    add(sub_menu, "LayersToggleView", "Activer / désactiver le calque");
    add(sub_menu, "LayersToggleLock", "Verrouiller / déverrouiller le calque");
    add(sub_menu, "LayersTogglePrint", "Tracer / ne pas tracer le calque");
    add(sub_menu, "LayersToggleConstruction", "Calque de construction");
    sub_menu->addSeparator();
    add(sub_menu, "LayersDefreezeAll", "Afficher tous les calques");
    add(sub_menu, "LayersFreezeAll", "Masquer tous les calques");
    add(sub_menu, "LayersUnlockAll", "Déverrouiller tous les calques");
    add(sub_menu, "LayersLockAll", "Verrouiller tous les calques");
    sub_menu->addSeparator();
    add(sub_menu, "LayersExportSelected", "Exporter les calques sélectionnés...");
    add(sub_menu, "LayersExportVisible", "Exporter les calques visibles...");
    format_menu->addSeparator();
    add(format_menu, "OptionsDrawing", "Unités, styles de cote et format papier...");

    // Outils
    tools_menu->clear();
    tools_menu->setTitle(FR("O&utils"));
    order_menu->setTitle(FR("Ordre de tracé"));
    add(order_menu, "OrderTop", "Mettre au premier plan");
    add(order_menu, "OrderBottom", "Mettre à l'arrière-plan");
    add(order_menu, "OrderRaise", "Placer au-dessus de l'objet");
    add(order_menu, "OrderLower", "Placer au-dessous de l'objet");
    tools_menu->addMenu(order_menu);
    info_menu->setTitle(FR("Renseignements"));
    add(info_menu, "InfoDist", "Distance");
    add(info_menu, "InfoDist2", "Distance objet - point");
    add(info_menu, "InfoAngle", "Angle");
    add(info_menu, "InfoArea", "Aire");
    add(info_menu, "InfoTotalLength", "Longueur totale de la sélection");
    add(info_menu, "InfoInside", "Point dans un contour");
    tools_menu->addMenu(info_menu);
    plugins_menu->setTitle(FR("Extensions"));
    tools_menu->addMenu(plugins_menu);
    add(tools_menu, "ToolRegenerateDimensions", "Régénérer les cotes");
    tools_menu->addSeparator();
    sub_menu = tools_menu->addMenu(FR("Personnaliser"));
    add(sub_menu, "InvokeMenuCreator", "Créer un menu...");
    add(sub_menu, "InvokeToolbarCreator", "Créer une barre d'outils...");
    add(sub_menu, "WidgetOptions", "Options de l'interface...");
    add(sub_menu, "DeviceOptions", "Options du périphérique...");
    add(sub_menu, "ReloadStyleSheet", "Recharger la feuille de style");
    tools_menu->addSeparator();
    add(tools_menu, "OptionsGeneral", "Options...");

    // Dessin
    QMenu* draw_menu = new QMenu(FR("&Dessin"), menu_bar);
    draw_menu->setObjectName("draw_menu");
    add(draw_menu, "DrawLine", "Ligne");
    add(draw_menu, "DrawPolyline", "Polyligne");
    add(draw_menu, "DrawLinePolygonCenCor", "Polygone");
    add(draw_menu, "DrawLineRectangle", "Rectangle");
    sub_menu = draw_menu->addMenu(QIcon(":/icons/arc_3_points.svg"), FR("Arc"));
    add(sub_menu, "DrawArc3P", "3 points");
    add(sub_menu, "DrawArc", "Centre, départ, angles");
    add(sub_menu, "DrawArcTangential", "Tangent (suite)");
    add(sub_menu, "DrawArcParallel", "Concentrique (décalé)");
    sub_menu = draw_menu->addMenu(QIcon(":/icons/circle.svg"), FR("Cercle"));
    add(sub_menu, "DrawCircle", "Centre, rayon (point)");
    add(sub_menu, "DrawCircleCR", "Centre, rayon (valeur)");
    add(sub_menu, "DrawCircle2P", "2 points");
    add(sub_menu, "DrawCircle2PR", "2 points, rayon");
    add(sub_menu, "DrawCircle3P", "3 points");
    sub_menu->addSeparator();
    add(sub_menu, "DrawCircleTan2", "Tangent, tangent, rayon");
    add(sub_menu, "DrawCircleTan3", "Tangent, tangent, tangent");
    add(sub_menu, "DrawCircleTan2_1P", "Tangent, tangent, point");
    add(sub_menu, "DrawCircleTan1_2P", "Tangent, 2 points");
    add(sub_menu, "DrawCircleParallel", "Concentrique (décalé)");
    add(sub_menu, "DrawCircleInscribe", "Inscrit");
    add(sub_menu, "DrawCircleByArc", "Depuis un arc");
    sub_menu = draw_menu->addMenu(QIcon(":/icons/spline.svg"), FR("Spline"));
    add(sub_menu, "DrawSplinePoints", "Points de lissage");
    add(sub_menu, "DrawSpline", "Sommets de contrôle");
    sub_menu = draw_menu->addMenu(QIcon(":/icons/ellipses.svg"), FR("Ellipse"));
    add(sub_menu, "DrawEllipseAxis", "Axe, extrémité");
    add(sub_menu, "DrawEllipseArcAxis", "Arc elliptique");
    add(sub_menu, "DrawEllipseCenter3Points", "Centre et 3 points");
    add(sub_menu, "DrawEllipse4Points", "4 points");
    add(sub_menu, "DrawEllipseFociPoint", "Foyers et point");
    add(sub_menu, "DrawEllipseInscribe", "Inscrite");
    sub_menu = draw_menu->addMenu(QIcon(":/icons/create_block.svg"), FR("Bloc"));
    add(sub_menu, "BlocksCreate", "Créer...");
    add(sub_menu, "BlocksInsert", "Insérer...");
    add(sub_menu, "BlocksEdit", "Modifier le bloc");
    add(sub_menu, "BlocksSave", "Enregistrer le bloc (WBLOC)...");
    add(draw_menu, "DrawPoint", "Point");
    add(draw_menu, "DrawHatch", "Hachures...");
    sub_menu = draw_menu->addMenu(QIcon(":/icons/text.svg"), FR("Texte"));
    add(sub_menu, "DrawMText", "Texte multiligne...");
    add(sub_menu, "DrawText", "Texte sur une ligne...");
    draw_menu->addSeparator();
    sub_menu = draw_menu->addMenu(QIcon(":/icons/line.svg"), FR("Autres lignes"));
    sub_menu->addActions(line_actions);
    sub_menu = draw_menu->addMenu(QIcon(":/icons/line_freehand.svg"), FR("Courbes"));
    sub_menu->addActions(curve_actions);

    // Cotation
    dimension_menu->clear();
    dimension_menu->setTitle(FR("Co&tation"));
    add(dimension_menu, "DimLinear", "Linéaire");
    add(dimension_menu, "DimAligned", "Alignée");
    add(dimension_menu, "DimLinearHor", "Linéaire horizontale");
    add(dimension_menu, "DimLinearVer", "Linéaire verticale");
    add(dimension_menu, "DimArc", "Longueur d'arc");
    dimension_menu->addSeparator();
    add(dimension_menu, "DimRadial", "Rayon");
    add(dimension_menu, "DimDiametric", "Diamètre");
    add(dimension_menu, "DimAngular", "Angulaire");
    dimension_menu->addSeparator();
    add(dimension_menu, "DimLeader", "Ligne de repère");
    dimension_menu->addSeparator();
    add(dimension_menu, "ToolRegenerateDimensions", "Régénérer les cotes");

    // Modification
    modify_menu->clear();
    modify_menu->setTitle(FR("&Modification"));
    add(modify_menu, "ModifyEntity", "Propriétés...");
    add(modify_menu, "ModifyAttributes", "Calque, couleur, type de ligne...");
    sub_menu = modify_menu->addMenu(FR("Copier les propriétés"));
    add(sub_menu, "PenPick", "Prendre le stylo d'un objet");
    add(sub_menu, "PenApply", "Appliquer le stylo à un objet");
    add(sub_menu, "PenCopy", "Copier le stylo");
    modify_menu->addSeparator();
    add(modify_menu, "ModifyDelete", "Effacer");
    add(modify_menu, "ModifyMove", "Déplacer / Copier");
    add(modify_menu, "ModifyMirror", "Miroir");
    add(modify_menu, "ModifyOffset", "Décaler");
    add(modify_menu, "ModifyDuplicate", "Dupliquer sur place");
    modify_menu->addSeparator();
    add(modify_menu, "ModifyRotate", "Rotation");
    add(modify_menu, "ModifyScale", "Échelle");
    add(modify_menu, "ModifyStretch", "Étirer");
    add(modify_menu, "ModifyTrimAmount", "Modifier la longueur");
    add(modify_menu, "ModifyTrim", "Ajuster / Prolonger");
    add(modify_menu, "ModifyTrim2", "Ajuster deux objets");
    add(modify_menu, "ModifyBreakDivide", "Coupure");
    add(modify_menu, "ModifyCut", "Couper en un point");
    add(modify_menu, "ModifyLineGap", "Interruption de ligne");
    add(modify_menu, "ModifyLineJoin", "Joindre");
    add(modify_menu, "ModifyBevel", "Chanfrein");
    add(modify_menu, "ModifyRound", "Raccord");
    modify_menu->addSeparator();
    add(modify_menu, "BlocksExplode", "Décomposer");
    add(modify_menu, "ModifyExplodeText", "Décomposer le texte en lettres");
    add(modify_menu, "ModifyMoveRotate", "Déplacer et pivoter");
    add(modify_menu, "ModifyRotate2", "Double rotation");
    add(modify_menu, "ModifyRevertDirection", "Inverser le sens");
    sub_menu = modify_menu->addMenu(QIcon(":/icons/polylines_polyline.svg"), FR("Polyligne"));
    sub_menu->addActions(polyline_actions);

    // Fenetre, Aide
    windows_menu->setTitle(FR("Fe&nêtre"));
    help_menu->setTitle(FR("Aid&e"));

    // Raccourcis AutoCAD
    if (QAction* a = a_map.value("ViewGrid", nullptr))
        a->setShortcuts({QKeySequence("F7"), QKeySequence("Ctrl+G")});
    if (QAction* a = a_map.value("RestrictOrthogonal", nullptr))
        a->setShortcut(QKeySequence("F8"));
    if (QAction* a = a_map.value("SnapGrid", nullptr))
        a->setShortcut(QKeySequence("F9"));
    if (QAction* a = a_map.value("ModifyEntity", nullptr))
        a->setShortcut(QKeySequence("Ctrl+1"));

    // pas d'icone sur les menus de la barre (sinon l'icone remplace le titre)
    for (QMenu* m : {dimension_menu, modify_menu, select_menu, info_menu, order_menu})
        m->setIcon(QIcon());

    menu_bar->addMenu(file_menu);
    menu_bar->addMenu(edit_menu);
    menu_bar->addMenu(view_menu);
    menu_bar->addMenu(insert_menu);
    menu_bar->addMenu(format_menu);
    menu_bar->addMenu(tools_menu);
    menu_bar->addMenu(draw_menu);
    menu_bar->addMenu(dimension_menu);
    menu_bar->addMenu(modify_menu);
    menu_bar->addMenu(windows_menu);
    menu_bar->addMenu(help_menu);
    Q_UNUSED(settings_menu);
    Q_UNUSED(widgets_menu);
}
