#include "llc_gui.h"
#include "llc_gui_inputbox.h"
#include "llc_gui_viewport.h"
#include "llc_gui_text.h"
#include "llc_gui_json_control.h"
#include "llc_rect_align.h"
#include "llc_png.h"
#include "llc_file.h"
#include "llc_path.h"
#include "llc_string_compose.h"

#include "llc_test_core.h"

GDEFINE_ENUM_TYPE(GUI_TEST_RESULT, ::llc::u0_t);
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, CREATE             ,  0, "A valid GUI control could not be created.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, TABLES             ,  1, "GUI control parallel storage lost index correspondence.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, PARENT             ,  2, "GUI parent and child linkage is inconsistent.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, INHERITED_STATE    ,  3, "A child did not inherit hidden or disabled state.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, INVALIDATION       ,  4, "Metric invalidation did not reach the control hierarchy.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, DELETE             ,  5, "Recursive deletion left a live control.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, REUSE              ,  6, "Control creation did not reuse a deleted slot.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, METRICS            ,  7, "GUI metrics are inconsistent with placement and alignment.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, PENDING_METRICS    ,  8, "Input processing published pending geometry.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, HOVER              ,  9, "GUI hit testing selected the wrong control.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, PRESS              , 10, "GUI press capture was lost or created an early action.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, CHILD_CROSSING     , 11, "Crossing a child cleared its parent drag press.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, OUTSIDE_CAPTURE    , 12, "Leaving a hierarchy cleared its held press.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, NO_HOVER           , 13, "No-hover input returned failure instead of the control-count sentinel.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, OUTSIDE_RELEASE    , 14, "Outside release retained press or generated action.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, DRAW               , 15, "GUI drawing did not modify a visible control area.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, HIDDEN_DRAW        , 16, "A hidden control changed the render target.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, KEYBOARD_SETUP     , 17, "Virtual-keyboard hierarchy or geometry is invalid.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, KEYBOARD_EVENT     , 18, "Virtual-keyboard event mapping is invalid.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, INPUTBOX           , 19, "Input-box hierarchy, visibility, or text state is invalid.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, VIEWPORT           , 20, "Viewport hierarchy or control geometry is invalid.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, STATE_QUERY        , 21, "A control-state query ignored its flag mask.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, STATE_MUTATION     , 22, "A masked control-state mutation stored or returned the wrong value.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, STATE_PRESS        , 23, "Pressed-state mutation violated release-to-action semantics.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, STATE_UNUSED       , 24, "Unused-state mutation violated the full-byte sentinel contract.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, STATE_EVENT        , 25, "A control-state mutation emitted the wrong event payload.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, STATE_REPEAT       , 26, "An unchanged control state emitted a redundant event.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, REPARENT           , 27, "Control reparenting left inconsistent parent or child storage.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, PARENT_REJECT      , 28, "A rejected parent assignment changed the hierarchy.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, DELETE_DETACH      , 29, "Non-recursive deletion left children attached to the deleted control.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, REUSE_RESET        , 30, "A reused control slot retained state from its previous lifetime.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, METRIC_ALIGN       , 31, "GUI metrics diverged from rectangle alignment.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, METRIC_AREA        , 32, "GUI total or client rectangles are inconsistent.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, METRIC_HIERARCHY   , 33, "Child metrics are inconsistent with the parent client rectangle.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, METRIC_CONSTRAINT  , 34, "GUI size constraints produced inconsistent metrics.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, METRIC_ATTACHMENT  , 35, "GUI size attachment produced inconsistent metrics.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, METRIC_STABILITY   , 36, "An unchanged metric update changed geometry or emitted an event.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, HIT_BOUNDARY       , 37, "GUI hit testing violated rectangle boundaries.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, HIT_ORDER          , 38, "GUI hit testing violated hierarchy or display order.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, HIT_ELIGIBILITY    , 39, "Hidden or disabled controls participated in hit testing.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, INPUT_SEQUENCE     , 40, "GUI hover, press, release, or action sequencing is inconsistent.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, INPUT_STABILITY    , 41, "Stable input retained stale events or changed control state.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, DRAW_PALETTE       , 42, "Control state selected the wrong drawing palette.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, DRAW_CLIENT        , 43, "Client drawing or suppression changed the wrong pixels.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, DRAW_BORDER        , 44, "Border drawing or suppression changed the wrong pixels.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, DRAW_ORDER         , 45, "GUI hierarchy drawing order is inconsistent.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, DRAW_CLIP          , 46, "GUI drawing escaped the target or control intersection.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, TEXT_WIDTH         , 47, "Fixed-cell text width is inconsistent.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, TEXT_RASTER        , 48, "Text rasterization produced inconsistent coordinates.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, TEXT_CLIP          , 49, "Text rasterization escaped the render target.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, TEXT_ALIGN         , 50, "Control text alignment is inconsistent with its client rectangle.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, TEXT_PALETTE       , 51, "Control text used the wrong palette face color.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, TEXT_STATE         , 52, "Hovered or pressed text did not preserve the one-pixel state offset.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, TEXT_FONT          , 53, "Control text selected the wrong raster font.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, IMAGE_ALIGN        , 54, "Control image alignment is inconsistent with its client rectangle.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, IMAGE_OFFSET       , 55, "Control image source offset selected the wrong texels.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, IMAGE_STATE        , 56, "Hovered image did not preserve the one-pixel state offset.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, IMAGE_INVERT       , 57, "Control image Y inversion produced the wrong texels.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, IMAGE_CLIP         , 58, "Control image escaped the target or client rectangle.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, KEYBOARD_GEOMETRY  , 59, "Virtual-keyboard control geometry is inconsistent.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, KEYBOARD_LABEL     , 60, "Virtual-keyboard control text is inconsistent.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, KEYBOARD_COMMAND   , 61, "Virtual-keyboard command mapping is inconsistent.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, KEYBOARD_INPUT     , 62, "Virtual-keyboard input did not preserve press-release activation.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, KEYBOARD_MOVE      , 63, "Moving the virtual-keyboard root detached its children.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, VIEWPORT_PRESS     , 64, "Viewport press aggregation ignored the root, title, or target control.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, VIEWPORT_ACTIVATE  , 65, "Viewport activation did not update display order or selection.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, VIEWPORT_FOLD      , 66, "Viewport folding did not preserve and restore client geometry or visibility.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, UPDATE_INITIALIZE  , 67, "GUI initialization must belong to metrics update, not drawing.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, DRAW_LAYOUT_STATE  , 68, "Drawing changed the last updated GUI layout state.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, UPDATE_RESIZE      , 69, "Target resize did not invalidate metrics during update.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, UPDATE_ZOOM        , 70, "Zoom change did not invalidate metrics during update.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, METRIC_RESIZE_EVENTS, 71, "Forced metric updates emitted redundant control-state events.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, HIERARCHY_CLIP, 72, "Child rendering or hit testing escaped its ancestor bounds.");
GDEFINE_ENUM_VALUED(GUI_TEST_RESULT, JSON_CONTROL, 73, "Control state JSON differs from its public representation.");

sttc ::llc::err_t testGUIHierarchyClipping(::llc::ATestError & errors) {
	::llc::SGUI gui = {};
	cnst ::llc::cid_t parent = ::llc::controlCreate(gui);
	cnst ::llc::cid_t child = ::llc::controlCreateChild(gui, parent);
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_CREATE, parent < 0 || child < 0);
	gui.Controls.Placement[parent].Area = {{10, 10}, {20, 20}};
	gui.Controls.Placement[child].Area = {{10, 10}, {20, 20}};
	cnst ::llc::cid_t controls[] = {parent, child};
	if_fail_fe(::llc::vccid{controls}.for_each([&](::llc::cid_t id) {
		gui.Controls.Placement[id].Border = gui.Controls.Placement[id].Margin = {};
		gui.Controls.Draw[id].NoBorder = gui.Controls.Draw[id].NoClient = true;
		gui.Controls.Text[id].Text = {};
		rtrn 0;
	}));
	::llc::img8bgra source = {}, target = {};
	if_fail_fe(source.resize(::llc::n2u2_t{20, 20}));
	if_fail_fe(target.resize(::llc::n2u2_t{64, 64}));
	cnst ::llc::bgra color = {0, 0, 255, 255};
	if_fail_fe(source.View.fill(color));
	if_fail_fe(target.View.fill({}));
	gui.Controls.Images[child].Image = source.View;
	if_fail_fe(::llc::guiUpdateMetrics(gui, target.metrics().u1(), true));
	if_fail_fe(::llc::guiDraw(gui, target.View));
	cnst ::llc::bgra drawnColor = {0, 0, 255, 0};
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_HIERARCHY_CLIP, target.View[25][25] != drawnColor || target.View[35][35] != ::llc::bgra{});
	::llc::SInput input = {};
	input.MouseCurrent.Position = {35, 35};
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_HIERARCHY_CLIP, ::llc::guiProcessInput(gui, input) != (::llc::err_t)gui.Controls.States.size());
	input.MouseCurrent.Position = {25, 25};
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_HIERARCHY_CLIP, ::llc::guiProcessInput(gui, input) != child);
	input.MousePrevious = input.MouseCurrent;
	input.MouseCurrent.ButtonState[0] = true;
	if_fail_fe(::llc::guiProcessInput(gui, input));
	input.MousePrevious = input.MouseCurrent;
	input.MouseCurrent.Position = {35, 35};
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_HIERARCHY_CLIP, ::llc::guiProcessInput(gui, input) != child || !gui.Controls.IsDragging(child));
	rtrn 0;
}

sttc ::llc::err_t testGUIUpdateDrawOrder(::llc::ATestError & errors) {
	::llc::SGUI gui = {};
	::llc::SInput input = {};
	::llc::img8bgra target = {};
	if_fail_fe(target.resize(::llc::n2u2_t{100, 80}));
	if_fail_fe(::llc::guiDraw(gui, target.View));
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_UPDATE_INITIALIZE, gui.LastSize.LengthSquared());
	cnst ::llc::cid_t control = ::llc::controlCreate(gui);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_CREATE, control < 0, "Control:%i.", control);
	auto & placement = gui.Controls.Placement[control];
	placement.Area = {{4, 4}, {20, 16}};
	placement.Align = ::llc::ALIGN_BOTTOM_RIGHT;
	(void)::llc::guiProcessInput(gui, input);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_UPDATE_INITIALIZE, gui.Controls.IsHovered(control));
	if_fail_fe(::llc::guiUpdateMetrics(gui, {80, 60}, false));
	cnst auto oldArea = gui.Controls.Area[control].Total.Global;
	cnst auto oldZoom = gui.LastZoom;
	cnst ::llc::n2u1_t oldSize = {80, 60};
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_UPDATE_INITIALIZE, gui.LastSize != oldSize);
	input.MouseCurrent.Position = oldArea.Offset + ::llc::n2s1_t{1, 1};
	placement.Area.Offset += ::llc::n2s1_t{10, 10};
	if_fail_fe(::llc::controlMetricsInvalidate(gui, control));
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_PENDING_METRICS, ::llc::guiProcessInput(gui, input) != control || gui.Controls.Area[control].Total.Global != oldArea);
	if_fail_fe(::llc::guiDraw(gui, target.View));
	if_fail_fe(::llc::controlDrawHierarchy(gui, control, target.View));
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_DRAW_LAYOUT_STATE, gui.LastSize != oldSize || gui.LastZoom != oldZoom || gui.Controls.Area[control].Total.Global != oldArea || gui.Controls.IsUpdated(control));
	if_fail_fe(::llc::guiUpdateMetrics(gui, target.metrics().u1(), false));
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_UPDATE_RESIZE, gui.LastSize != target.metrics().u1() || gui.Controls.Area[control].Total.Global == oldArea);
	cnst auto resizedArea = gui.Controls.Area[control].Total.Global;
	if_fail_fe(target.resize(::llc::n2u2_t{120, 100}));
	if_fail_fe(::llc::guiDraw(gui, target.View));
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_DRAW_LAYOUT_STATE, gui.Controls.Area[control].Total.Global != resizedArea);
	if_fail_fe(::llc::guiUpdateMetrics(gui, target.metrics().u1(), true));
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_UPDATE_RESIZE, gui.Controls.Area[control].Total.Global == resizedArea);
	cnst auto beforeZoom = gui.Controls.Area[control].Total.Global;
	gui.Zoom.ZoomLevel *= 2;
	if_fail_fe(::llc::guiDraw(gui, target.View));
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_DRAW_LAYOUT_STATE, gui.LastZoom != oldZoom || gui.Controls.Area[control].Total.Global != beforeZoom);
	if_fail_fe(::llc::guiUpdateMetrics(gui, target.metrics().u1(), true));
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_UPDATE_ZOOM, gui.LastZoom != gui.Zoom || gui.Controls.Area[control].Total.Global == beforeZoom);
	gui.Controls.EventQueue.clear();
	for(::llc::u1_t width = 121; width < 140; ++width) {
		if_fail_fe(::llc::guiUpdateMetrics(gui, {width, 100}, true));
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_METRIC_RESIZE_EVENTS, gui.Controls.EventQueue.size(), "Width:%u events:%u.", width, gui.Controls.EventQueue.size());
	}
	rtrn 0;
}

sttc ::llc::err_t testGUITextFontCreate(::llc::po<::llc::SRasterFont> & font, ::llc::n2u0_c & charSize) {
	font->CharSize = charSize;
	if_fail_fe(font->Texture.resize(16U * charSize.x, 16U * charSize.y));
	rtrn font->Texture.Texels.fill(0);
}

sttc ::llc::err_t testGUITextCore(::llc::ATestError & errors) {
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_TEXT_WIDTH, ::llc::textLineCalcWidth({3, 5}, "TEXT") != 12);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_TEXT_WIDTH, ::llc::textLineCalcWidth({3, 5}, {}) != 0);
	::llc::po<::llc::SRasterFont> font = {};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_TEXT_RASTER, 0 > ::testGUITextFontCreate(font, {2, 2}), "%s", "Font creation failed.");
	cnst ::llc::u0_t character = 'A';
	cnst ::llc::n2u2_t cell = {(character % 16U) * 2U, (character / 16U) * 2U};
	font->Texture.View[(cell.y + 0U) * font->Texture.Pitch + cell.x + 1U] = true;
	font->Texture.View[(cell.y + 1U) * font->Texture.Pitch + cell.x + 0U] = true;
	::llc::apod<::llc::n2u1_t> coordinates = {{99, 98}};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_TEXT_RASTER, 0 > ::llc::textLineRaster({8, 6}, font->CharSize, {{2, 1}, {4, 2}}, font->Texture, "AA", coordinates), "%s", "Raster failed.");
	LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_TEXT_RASTER, coordinates.size() != 5, "Coordinate count:%u expected:5.", coordinates.size());
	stxp ::llc::n2u1_t expected[] = {{99, 98}, {3, 1}, {2, 2}, {5, 1}, {4, 2}};
	for(::llc::u2_t iCoord = 0; iCoord < ::llc::size(expected) && iCoord < coordinates.size(); ++iCoord)
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_TEXT_RASTER, coordinates[iCoord] != expected[iCoord], "Coordinate:%u actual:{%u,%u} expected:{%u,%u}.", iCoord, coordinates[iCoord].x, coordinates[iCoord].y, expected[iCoord].x, expected[iCoord].y);
	coordinates.clear();
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_TEXT_CLIP, 0 > ::llc::textLineRaster({3, 2}, font->CharSize, {{-1, -1}, {4, 2}}, font->Texture, "AA", coordinates), "%s", "Clipped raster failed.");
	cnst ::llc::n2u1_t clipped = {1, 0};
	LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_TEXT_CLIP, coordinates.size() != 1 || coordinates[0] != clipped, "Coordinate count:%u.", coordinates.size());
	rtrn 0;
}

sttc ::llc::err_t testGUIStateEvent(::llc::ATestError & errors, cnst ::llc::TQueueSystemEvent & queue, ::llc::u2_c iEvent, ::llc::cid_t expectedId, ::llc::GUI_CONTROL_FLAG expectedClear, ::llc::GUI_CONTROL_FLAG expectedSet) {
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_STATE_EVENT, queue.size() <= iEvent || 0 == queue[iEvent].get_ref(), "Event:%u queue size:%u.", iEvent, queue.size());
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_STATE_EVENT, queue[iEvent]->Type != ::llc::SYSTEM_EVENT_GUI, "Event:%u parent type:%u.", iEvent, (::llc::u2_t)queue[iEvent]->Type);
	::llc::SEView<::llc::EVENT_GUI_CONTROL> childEvent = {};
	::llc::err_t dispatchResult;
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_STATE_EVENT, ::llc::failed((dispatchResult = ::llc::eventExtractAndHandle<::llc::EVENT_GUI_CONTROL>(*queue[iEvent], [&childEvent](cnst ::llc::SEView<::llc::EVENT_GUI_CONTROL> & eventView) { childEvent = eventView; rtrn 0; }))) || childEvent.Type != ::llc::EVENT_GUI_CONTROL_StateChange, "Event:%u dispatch:%i child:%u.", iEvent, dispatchResult, (::llc::u2_t)childEvent.Type);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_STATE_EVENT, childEvent.Data.byte_count() != szof(::llc::SChangeControlState), "Event:%u payload:%u.", iEvent, childEvent.Data.byte_count());
	::llc::vcu0_t payload = childEvent.Data;
	::llc::SChangeControlState stateChange = {};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_STATE_EVENT, ::llc::failed(::llc::loadPOD(payload, stateChange)), "Event:%u payload load failed.", iEvent);
	LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_STATE_EVENT, payload.size() || stateChange.Id != expectedId || stateChange.Clear != expectedClear || stateChange.Set != expectedSet, "Event:%u id:%i clear:0x%X set:0x%X.", iEvent, stateChange.Id, (::llc::u2_t)stateChange.Clear, (::llc::u2_t)stateChange.Set);
	rtrn 0;
}

sttc ::llc::err_t testGUIControlStateQueries(::llc::ATestError & errors) {
	for(::llc::u2_t iFlag = 0; iFlag < 0x100U; ++iFlag)
	for(::llc::u2_t iMask = 0; iMask < 0x100U; ++iMask) {
		::llc::SControlState state = {};
		state.Flag = (::llc::GUI_CONTROL_FLAG)iFlag;
		state.Mask = (::llc::GUI_CONTROL_FLAG)iMask;
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_STATE_QUERY, state.IsHidden  () != (0 != (iFlag & iMask & ::llc::GUI_CONTROL_FLAG_Hidden  )), "Hidden flag:0x%02X mask:0x%02X.", iFlag, iMask);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_STATE_QUERY, state.IsDisabled() != (0 != (iFlag & iMask & ::llc::GUI_CONTROL_FLAG_Disabled)), "Disabled flag:0x%02X mask:0x%02X.", iFlag, iMask);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_STATE_QUERY, state.IsHovered () != (0 != (iFlag & iMask & ::llc::GUI_CONTROL_FLAG_Hovered )), "Hovered flag:0x%02X mask:0x%02X.", iFlag, iMask);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_STATE_QUERY, state.IsPressed () != (0 != (iFlag & iMask & ::llc::GUI_CONTROL_FLAG_Pressed )), "Pressed flag:0x%02X mask:0x%02X.", iFlag, iMask);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_STATE_QUERY, state.IsFocused () != (0 != (iFlag & iMask & ::llc::GUI_CONTROL_FLAG_Focused )), "Focused flag:0x%02X mask:0x%02X.", iFlag, iMask);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_STATE_QUERY, state.IsSelected() != (0 != (iFlag & iMask & ::llc::GUI_CONTROL_FLAG_Selected)), "Selected flag:0x%02X mask:0x%02X.", iFlag, iMask);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_STATE_QUERY, state.IsUpdated () != (0 != (iFlag & iMask & ::llc::GUI_CONTROL_FLAG_Updated )), "Updated flag:0x%02X mask:0x%02X.", iFlag, iMask);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_STATE_QUERY, state.IsAction  () != (0 != (iFlag & iMask & ::llc::GUI_CONTROL_FLAG_Action  )), "Action flag:0x%02X mask:0x%02X.", iFlag, iMask);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_STATE_QUERY, state.IsUnused  () != (iFlag == ::llc::GUI_CONTROL_FLAG_Unused), "Unused flag:0x%02X mask:0x%02X.", iFlag, iMask);
	}
	rtrn 0;
}

tplt<tpnm TSetter>
sttc ::llc::err_t testGUIControlStateSetter(::llc::ATestError & errors, ::llc::GUI_CONTROL_FLAG bit, TSetter setter) {
	for(::llc::u2_t iFlag = 0; iFlag < 0x100U; ++iFlag)
	for(::llc::u2_t iMask = 0; iMask < 0x100U; ++iMask)
	for(::llc::u2_t iValue = 0; iValue < 2; ++iValue) {
		cnst ::llc::GUI_CONTROL_FLAG mask = (::llc::GUI_CONTROL_FLAG)iMask;
		::llc::GUI_CONTROL_FLAG state = (::llc::GUI_CONTROL_FLAG)iFlag;
		cnst ::llc::GUI_CONTROL_FLAG returned = setter(state, mask, 0 != iValue);
		cnst ::llc::GUI_CONTROL_FLAG expected = (::llc::GUI_CONTROL_FLAG)((iMask & bit) ? (iValue ? iFlag | bit : iFlag & ~bit) : iFlag);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_STATE_MUTATION, state != expected || returned != expected, "Flag:0x%02X mask:0x%02X value:%u stored:0x%02X returned:0x%02X expected:0x%02X.", iFlag, iMask, iValue, (::llc::u2_t)state, (::llc::u2_t)returned, (::llc::u2_t)expected);
	}
	rtrn 0;
}

sttc ::llc::err_t testGUIControlStateMutations(::llc::ATestError & errors) {
	if_fail_fe(::testGUIControlStateSetter(errors, ::llc::GUI_CONTROL_FLAG_Hidden  , ::llc::setHidden));
	if_fail_fe(::testGUIControlStateSetter(errors, ::llc::GUI_CONTROL_FLAG_Disabled, ::llc::setDisabled));
	if_fail_fe(::testGUIControlStateSetter(errors, ::llc::GUI_CONTROL_FLAG_Hovered , ::llc::setHovered));
	if_fail_fe(::testGUIControlStateSetter(errors, ::llc::GUI_CONTROL_FLAG_Focused , ::llc::setFocused));
	if_fail_fe(::testGUIControlStateSetter(errors, ::llc::GUI_CONTROL_FLAG_Selected, static_cast<decltype(&::llc::setHidden)>(::llc::setSelected)));
	if_fail_fe(::testGUIControlStateSetter(errors, ::llc::GUI_CONTROL_FLAG_Updated , ::llc::setUpdated));
	if_fail_fe(::testGUIControlStateSetter(errors, ::llc::GUI_CONTROL_FLAG_Action  , ::llc::setAction));
	for(::llc::u2_t iFlag = 0; iFlag < 0x100U; ++iFlag)
	for(::llc::u2_t iMask = 0; iMask < 0x100U; ++iMask)
	for(::llc::u2_t iValue = 0; iValue < 2; ++iValue) {
		cnst ::llc::GUI_CONTROL_FLAG mask = (::llc::GUI_CONTROL_FLAG)iMask;
		::llc::GUI_CONTROL_FLAG state = (::llc::GUI_CONTROL_FLAG)iFlag;
		cnst ::llc::GUI_CONTROL_FLAG returned = ::llc::setPressed(state, mask, 0 != iValue);
		::llc::u2_t expected = (iMask & ::llc::GUI_CONTROL_FLAG_Pressed) ? (iValue ? iFlag | ::llc::GUI_CONTROL_FLAG_Pressed : iFlag & ~::llc::GUI_CONTROL_FLAG_Pressed) : iFlag;
		if(0 == iValue && (iFlag & iMask & ::llc::GUI_CONTROL_FLAG_Pressed) && (iFlag & iMask & ::llc::GUI_CONTROL_FLAG_Hovered) && (iMask & ::llc::GUI_CONTROL_FLAG_Action))
			expected |= ::llc::GUI_CONTROL_FLAG_Action;
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_STATE_PRESS, state != expected || returned != expected, "Flag:0x%02X mask:0x%02X value:%u stored:0x%02X returned:0x%02X expected:0x%02X.", iFlag, iMask, iValue, (::llc::u2_t)state, (::llc::u2_t)returned, expected);
	}
	for(::llc::u2_t iFlag = 0; iFlag < 0x100U; ++iFlag)
	for(::llc::u2_t iValue = 0; iValue < 2; ++iValue) {
		::llc::GUI_CONTROL_FLAG state = (::llc::GUI_CONTROL_FLAG)iFlag;
		cnst ::llc::GUI_CONTROL_FLAG returned = ::llc::setUnused(state, 0 != iValue);
		cnst ::llc::GUI_CONTROL_FLAG expected = iValue ? ::llc::GUI_CONTROL_FLAG_Unused : (::llc::GUI_CONTROL_FLAG)0;
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_STATE_UNUSED, state != expected || returned != expected, "Flag:0x%02X value:%u stored:0x%02X returned:0x%02X.", iFlag, iValue, (::llc::u2_t)state, (::llc::u2_t)returned);
	}
	rtrn 0;
}

sttc ::llc::err_t testGUIControlStateEvents(::llc::ATestError & errors) {
	::llc::SControlTable controls = {};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_STATE_EVENT, 0 > controls.States.resize(1), "%s", "State allocation failed.");
	controls.SetHovered(0, true);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_STATE_EVENT, false == controls.IsHovered(0));
	if_fail_fe(::testGUIStateEvent(errors, controls.EventQueue, 0, 0, {}, ::llc::GUI_CONTROL_FLAG_Hovered));
	controls.SetHovered(0, true);
	LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_STATE_REPEAT, controls.EventQueue.size() != 1, "Queue size:%u expected:1.", controls.EventQueue.size());
	controls.SetPressed(0, true);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_STATE_PRESS, false == controls.IsPressed(0) || controls.IsAction(0));
	if_fail_fe(::testGUIStateEvent(errors, controls.EventQueue, 1, 0, {}, ::llc::GUI_CONTROL_FLAG_Pressed));
	controls.SetPressed(0, false);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_STATE_PRESS, controls.IsPressed(0) || false == controls.IsAction(0));
	if_fail_fe(::testGUIStateEvent(errors, controls.EventQueue, 2, 0, ::llc::GUI_CONTROL_FLAG_Pressed, ::llc::GUI_CONTROL_FLAG_Action));
	controls.SetAction(0, false);
	if_fail_fe(::testGUIStateEvent(errors, controls.EventQueue, 3, 0, ::llc::GUI_CONTROL_FLAG_Action, {}));
	controls.States[0].Mask = ::llc::bit_clear(::llc::GUI_CONTROL_FLAG_All, ::llc::GUI_CONTROL_FLAG_Hidden);
	controls.SetHidden(0, true);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_STATE_MUTATION, controls.IsHidden(0));
	LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_STATE_REPEAT, controls.EventQueue.size() != 4, "Queue size:%u expected:4.", controls.EventQueue.size());
	rtrn 0;
}

sttc ::llc::err_t testGUIControlLifecycle(::llc::ATestError & errors) {
	::llc::SGUI gui = {};
	cnst ::llc::cid_t root = ::llc::controlCreate(gui);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_CREATE, root < 0, "Root result:%i.", root);
	cnst ::llc::cid_t child = ::llc::controlCreateChild(gui, root);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_CREATE, child < 0, "Child result:%i.", child);
	cnst ::llc::u2_t count = gui.Controls.States.size();
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_TABLES, gui.Controls.Placement.size() != count || gui.Controls.Area.size() != count || gui.Controls.Constraints.size() != count || gui.Controls.Draw.size() != count || gui.Controls.Text.size() != count || gui.Controls.Images.size() != count || gui.Controls.Children.size() != count);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_PARENT, gui.Controls.States[child].Parent != root || gui.Controls.Children[root].size() != 1 || gui.Controls.Children[root][0] != child);
	gui.Controls.SetHidden(root, true);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_INHERITED_STATE, false == ::llc::controlHidden(gui, child));
	gui.Controls.SetHidden(root, false);
	gui.Controls.SetDisabled(root, true);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_INHERITED_STATE, false == ::llc::controlDisabled(gui, child));
	gui.Controls.SetDisabled(root, false);
	cnst ::llc::cid_t parentNew = ::llc::controlCreate(gui);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_CREATE, parentNew < 0, "Second parent result:%i.", parentNew);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_REPARENT, 0 > ::llc::controlSetParent(gui, child, parentNew), "%s", "Reparent failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_REPARENT, gui.Controls.States[child].Parent != parentNew || gui.Controls.Children[root].size() || gui.Controls.Children[parentNew].size() != 1 || gui.Controls.Children[parentNew][0] != child);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_REPARENT, 0 > ::llc::controlSetParent(gui, child, parentNew), "%s", "Repeated parent failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_REPARENT, gui.Controls.Children[parentNew].size() != 1);
	cnst ::llc::cid_t parentBeforeReject = gui.Controls.States[child].Parent;
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_PARENT_REJECT, 0 <= ::llc::controlSetParent(gui, child, (::llc::cid_t)0x7FFF));
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_PARENT_REJECT, gui.Controls.States[child].Parent != parentBeforeReject || gui.Controls.Children[parentNew].size() != 1);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_PARENT_REJECT, 0 <= ::llc::controlSetParent(gui, child, child));
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_PARENT_REJECT, gui.Controls.States[child].Parent != parentBeforeReject || gui.Controls.Children[parentNew].size() != 1);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_PARENT_REJECT, 0 <= ::llc::controlSetParent(gui, parentNew, child));
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_PARENT_REJECT, gui.Controls.States[parentNew].Parent != ::llc::CID_INVALID || gui.Controls.Children[parentNew].size() != 1);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_REPARENT, 0 > ::llc::controlSetParent(gui, child, ::llc::CID_INVALID), "%s", "Detach failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_REPARENT, gui.Controls.States[child].Parent != ::llc::CID_INVALID || gui.Controls.Children[parentNew].size());
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_REPARENT, 0 > ::llc::controlSetParent(gui, child, parentNew), "%s", "Reattach failed.");
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_DELETE_DETACH, 0 > ::llc::controlDelete(gui, parentNew, false), "%s", "Non-recursive delete failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_DELETE_DETACH, false == ::llc::controlInvalid(gui, parentNew) || ::llc::controlInvalid(gui, child) || gui.Controls.States[child].Parent != ::llc::CID_INVALID);
	cnst ::llc::cid_t reusedParent = ::llc::controlCreate(gui);
	LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_REUSE, reusedParent != parentNew, "Reused:%i expected:%i.", reusedParent, parentNew);
	gui.Controls.Placement[reusedParent].Area = {{7, 9}, {31, 27}};
	gui.Controls.Text[reusedParent].Text = "STALE";
	gui.Controls.Draw[reusedParent].FrameOut = true;
	gui.Controls.SetSelected(reusedParent, true);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_DELETE, 0 > ::llc::controlDelete(gui, reusedParent, true), "%s", "Prepared-slot delete failed.");
	cnst ::llc::cid_t resetControl = ::llc::controlCreate(gui);
	LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_REUSE, resetControl != reusedParent, "Reused:%i expected:%i.", resetControl, reusedParent);
	cnst ::llc::SControlPlacement placementDefault = {};
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_REUSE_RESET, gui.Controls.States[resetControl].Parent != ::llc::CID_INVALID || gui.Controls.States[resetControl].Flag || gui.Controls.Placement[resetControl].Area != placementDefault.Area || gui.Controls.Text[resetControl].Text.size() || gui.Controls.Draw[resetControl].FrameOut || gui.Controls.Children[resetControl].size());
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_REPARENT, 0 > ::llc::controlSetParent(gui, child, root), "%s", "Recursive hierarchy restore failed.");
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, {120, 90}, true), "%s", "Initial metrics failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_METRICS, false == gui.Controls.IsUpdated(root) || false == gui.Controls.IsUpdated(child));
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_INVALIDATION, 0 > ::llc::controlMetricsInvalidate(gui, root), "%s", "Invalidation failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_INVALIDATION, gui.Controls.IsUpdated(root) || gui.Controls.IsUpdated(child));
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_DELETE, 0 > ::llc::controlDelete(gui, root, true), "%s", "Recursive delete failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_DELETE, false == ::llc::controlInvalid(gui, root) || false == ::llc::controlInvalid(gui, child));
	cnst ::llc::cid_t reused = ::llc::controlCreate(gui);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_CREATE, reused < 0, "Reuse result:%i.", reused);
	LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_REUSE, reused != root, "Reused:%i, expected:%i.", reused, root);
	rtrn 0;
}

sttc ::llc::err_t testGUIMetricAlignment(::llc::ATestError & errors) {
	stxp ::llc::ALIGN alignments[] =
		{ ::llc::ALIGN_TOP_LEFT, ::llc::ALIGN_TOP_RIGHT, ::llc::ALIGN_BOTTOM_LEFT, ::llc::ALIGN_BOTTOM_RIGHT
		, ::llc::ALIGN_CENTER_TOP, ::llc::ALIGN_CENTER_BOTTOM, ::llc::ALIGN_CENTER_LEFT, ::llc::ALIGN_CENTER_RIGHT, ::llc::ALIGN_CENTER
		};
	::llc::SGUI gui = {};
	cnst ::llc::cid_t control = ::llc::controlCreate(gui);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_CREATE, control < 0, "Control result:%i.", control);
	::llc::SControlPlacement & placement = gui.Controls.Placement[control];
	placement.Area = {{7, 11}, {20, 14}};
	placement.Margin = placement.Border = {};
	cnst ::llc::n2u1_t targetSize = {100, 80};
	for(::llc::u2_t iAlign = 0; iAlign < ::llc::size(alignments); ++iAlign) {
		placement.Align = alignments[iAlign];
		::llc::rect2s1_t expected = {};
		::llc::realignRectangle(targetSize.u2(), placement.Area, expected, placement.Align);
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRIC_ALIGN, 0 > ::llc::guiUpdateMetrics(gui, targetSize, true), "Alignment:%s.", ::llc::get_value_namep(placement.Align));
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_METRIC_ALIGN, gui.Controls.Area[control].Total.Local != expected, "Alignment:%s.", ::llc::get_value_namep(placement.Align));
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_METRIC_ALIGN, gui.Controls.Area[control].Total.Global != expected, "Alignment:%s.", ::llc::get_value_namep(placement.Align));
	}
	rtrn 0;
}

sttc ::llc::err_t testGUIMetricAreas(::llc::ATestError & errors) {
	::llc::SGUI gui = {};
	cnst ::llc::cid_t control = ::llc::controlCreate(gui);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_CREATE, control < 0, "Control result:%i.", control);
	::llc::SControlPlacement & placement = gui.Controls.Placement[control];
	placement.Area = {{10, 12}, {50, 40}};
	placement.Margin = {2, 3, 4, 5};
	placement.Border = {1, 2, 3, 4};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRIC_AREA, 0 > ::llc::guiUpdateMetrics(gui, {100, 80}, true), "%s", "Area metrics failed.");
	cnst ::llc::SControlArea & area = gui.Controls.Area[control];
	cnst ::llc::rect2s1_t totalExpected = placement.Area;
	cnst ::llc::rect2s1_t clientLocalExpected = {{3, 5}, {40, 26}};
	cnst ::llc::rect2s1_t clientGlobalExpected = {{13, 17}, {40, 26}};
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_METRIC_AREA, area.Total.Local != totalExpected);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_METRIC_AREA, area.Total.Global != totalExpected);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_METRIC_AREA, area.Client.Local != clientLocalExpected);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_METRIC_AREA, area.Client.Global != clientGlobalExpected);
	rtrn 0;
}

sttc ::llc::err_t testGUIMetricHierarchy(::llc::ATestError & errors) {
	::llc::SGUI gui = {};
	cnst ::llc::cid_t parent = ::llc::controlCreate(gui);
	cnst ::llc::cid_t child = ::llc::controlCreateChild(gui, parent);
	cnst ::llc::cid_t unrelated = ::llc::controlCreate(gui);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_CREATE, parent < 0 || child < 0 || unrelated < 0, "Parent:%i child:%i unrelated:%i.", parent, child, unrelated);
	gui.Controls.Placement[parent].Area = {{10, 12}, {60, 40}};
	gui.Controls.Placement[parent].Margin = gui.Controls.Placement[parent].Border = {1, 1, 1, 1};
	gui.Controls.Placement[child].Area = {{4, 5}, {20, 10}};
	gui.Controls.Placement[child].Margin = gui.Controls.Placement[child].Border = {};
	gui.Controls.Placement[child].Align = ::llc::ALIGN_BOTTOM_RIGHT;
	gui.Controls.Placement[unrelated].Area = {{70, 2}, {10, 10}};
	gui.Controls.Placement[unrelated].Margin = gui.Controls.Placement[unrelated].Border = {};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRIC_HIERARCHY, 0 > ::llc::guiUpdateMetrics(gui, {100, 80}, true), "%s", "Hierarchy metrics failed.");
	::llc::rect2s1_t childLocalExpected = {};
	::llc::realignRectangle(gui.Controls.Area[parent].Client.Global.Size.u2(), gui.Controls.Placement[child].Area, childLocalExpected, gui.Controls.Placement[child].Align);
	cnst ::llc::n2s1_t childGlobalExpected = childLocalExpected.Offset + gui.Controls.Area[parent].Client.Global.Offset;
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_METRIC_HIERARCHY, gui.Controls.Area[child].Total.Local != childLocalExpected);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_METRIC_HIERARCHY, gui.Controls.Area[child].Total.Global.Offset != childGlobalExpected);
	cnst ::llc::SControlRectangle unrelatedBefore = gui.Controls.Area[unrelated].Total;
	cnst ::llc::u2_t eventsBefore = gui.Controls.EventQueue.size();
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_INVALIDATION, 0 > ::llc::controlMetricsInvalidate(gui, parent), "%s", "Hierarchy invalidation failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_INVALIDATION, gui.Controls.IsUpdated(parent) || gui.Controls.IsUpdated(child) || false == gui.Controls.IsUpdated(unrelated));
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRIC_HIERARCHY, 0 > ::llc::guiUpdateMetrics(gui, {100, 80}, false), "%s", "Hierarchy recalculation failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_METRIC_HIERARCHY, false == gui.Controls.IsUpdated(parent) || false == gui.Controls.IsUpdated(child));
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_METRIC_HIERARCHY, gui.Controls.Area[unrelated].Total.Local != unrelatedBefore.Local || gui.Controls.Area[unrelated].Total.Global != unrelatedBefore.Global);
	cnst ::llc::u2_t eventsAfterRecalculation = gui.Controls.EventQueue.size();
	LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_METRIC_HIERARCHY, eventsAfterRecalculation != eventsBefore + 4, "Events before:%u after:%u expected:%u.", eventsBefore, eventsAfterRecalculation, eventsBefore + 4);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRIC_STABILITY, 0 > ::llc::guiUpdateMetrics(gui, {100, 80}, false), "%s", "Stable metrics failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_METRIC_STABILITY, gui.Controls.EventQueue.size() != eventsAfterRecalculation);
	rtrn 0;
}

sttc ::llc::err_t testGUIMetricConstraints(::llc::ATestError & errors) {
	::llc::SGUI gui = {};
	cnst ::llc::cid_t reference = ::llc::controlCreate(gui);
	cnst ::llc::cid_t constrained = ::llc::controlCreate(gui);
	cnst ::llc::cid_t attached = ::llc::controlCreate(gui);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_CREATE, reference < 0 || constrained < 0 || attached < 0, "Reference:%i constrained:%i attached:%i.", reference, constrained, attached);
	gui.Controls.Placement[reference].Area = {{5, 5}, {37, 23}};
	gui.Controls.Placement[constrained].Area = {{0, 0}, {5, 80}};
	gui.Controls.Placement[attached].Area = {{9, 11}, {3, 4}};
	for(::llc::cid_t control : {reference, constrained, attached})
		gui.Controls.Placement[control].Margin = gui.Controls.Placement[control].Border = {};
	gui.Controls.Constraints[constrained].SizeMinMax = {{10, 12}, {30, 40}};
	gui.Controls.Constraints[attached].AttachSizeToControl = {reference, attached};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRIC_CONSTRAINT, 0 > ::llc::guiUpdateMetrics(gui, {100, 80}, true), "%s", "Constraint metrics failed.");
	cnst ::llc::n2s1_t constrainedExpected = {10, 40};
	cnst ::llc::n2s1_t attachedExpected = {37, 80};
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_METRIC_CONSTRAINT, gui.Controls.Area[constrained].Total.Global.Size != constrainedExpected);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_METRIC_CONSTRAINT, gui.Controls.Area[constrained].Client.Global.Size != constrainedExpected);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_METRIC_ATTACHMENT, gui.Controls.Area[attached].Total.Global.Size != attachedExpected);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_METRIC_ATTACHMENT, gui.Controls.Area[attached].Client.Global.Size != attachedExpected);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_METRIC_ATTACHMENT, gui.Controls.Area[attached].Total.Global.Offset != ::llc::n2s1_t{});
	gui.Controls.Placement[reference].Area.Size = {29, 17};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRIC_ATTACHMENT, 0 > ::llc::guiUpdateMetrics(gui, {90, 70}, true), "%s", "Attachment recalculation failed.");
	cnst ::llc::n2s1_t attachedChangedExpected = {29, 70};
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_METRIC_ATTACHMENT, gui.Controls.Area[attached].Total.Global.Size != attachedChangedExpected);
	rtrn 0;
}

sttc ::llc::err_t testGUIHitTesting(::llc::ATestError & errors) {
	::llc::SGUI gui = {};
	cnst ::llc::cid_t back = ::llc::controlCreate(gui);
	cnst ::llc::cid_t front = ::llc::controlCreate(gui);
	cnst ::llc::cid_t child = ::llc::controlCreateChild(gui, front);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_CREATE, back < 0 || front < 0 || child < 0, "Back:%i front:%i child:%i.", back, front, child);
	gui.Controls.Placement[back ].Area = {{ 0,  0}, {40, 40}};
	gui.Controls.Placement[front].Area = {{10, 10}, {40, 40}};
	gui.Controls.Placement[child].Area = {{ 5,  5}, {10, 10}};
	for(::llc::cid_t control : {back, front, child})
		gui.Controls.Placement[control].Margin = gui.Controls.Placement[control].Border = {};
	gui.LastSize = {80, 60};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, gui.LastSize, true), "%s", "Hit-test metrics failed.");
	::llc::SInput input = {};
	input.MouseCurrent.Position = {5, 5};
	LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_HIT_BOUNDARY, ::llc::guiProcessInput(gui, input) != back, "Expected back control:%i.", back);
	input.MouseCurrent.Position = {10, 10};
	LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_HIT_ORDER, ::llc::guiProcessInput(gui, input) != front, "Expected front control:%i.", front);
	input.MouseCurrent.Position = {15, 15};
	LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_HIT_ORDER, ::llc::guiProcessInput(gui, input) != child, "Expected child control:%i.", child);
	input.MouseCurrent.Position = {50, 20};
	LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_HIT_BOUNDARY, ::llc::guiProcessInput(gui, input) != (::llc::err_t)gui.Controls.States.size(), "Right edge accepted at x:%i.", input.MouseCurrent.Position.x);
	input.MouseCurrent.Position = {20, 50};
	LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_HIT_BOUNDARY, ::llc::guiProcessInput(gui, input) != (::llc::err_t)gui.Controls.States.size(), "Bottom edge accepted at y:%i.", input.MouseCurrent.Position.y);
	input.MouseCurrent.Position = {15, 15};
	gui.Controls.SetHidden(child, true);
	LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_HIT_ELIGIBILITY, ::llc::guiProcessInput(gui, input) != front, "Hidden child selected:%i.", child);
	gui.Controls.SetHidden(child, false);
	gui.Controls.SetDisabled(child, true);
	LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_HIT_ELIGIBILITY, ::llc::guiProcessInput(gui, input) != front, "Disabled child selected:%i.", child);
	gui.Controls.SetDisabled(child, false);
	gui.Controls.SetDisabled(front, true);
	LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_HIT_ELIGIBILITY, ::llc::guiProcessInput(gui, input) != back, "Disabled root hierarchy selected:%i.", front);
	gui.Controls.SetDisabled(front, false);
	gui.Controls.SetHidden(front, true);
	LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_HIT_ELIGIBILITY, ::llc::guiProcessInput(gui, input) != back, "Hidden root hierarchy selected:%i.", front);
	rtrn 0;
}

sttc ::llc::err_t testGUIAutomaticFront(::llc::ATestError & errors) {
	::llc::SGUI gui = {};
	cnst ::llc::cid_t root = ::llc::controlCreate(gui);
	cnst ::llc::cid_t back = ::llc::controlCreateChild(gui, root);
	cnst ::llc::cid_t front = ::llc::controlCreateChild(gui, root);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_CREATE, root < 0 || back < 0 || front < 0, "Root:%i back:%i front:%i.", root, back, front);
	gui.Controls.Placement[root ].Area = {{ 0,  0}, {80, 60}};
	gui.Controls.Placement[back ].Area = {{ 0,  0}, {40, 40}};
	gui.Controls.Placement[front].Area = {{10, 10}, {40, 40}};
	for(::llc::cid_t control : {root, back, front})
		gui.Controls.Placement[control].Margin = gui.Controls.Placement[control].Border = {};
	gui.LastSize = {80, 60};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, gui.LastSize, true), "%s", "Fronting metrics failed.");
	::llc::SInput input = {};
	input.MouseCurrent.Position = {15, 15};
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_HIT_ORDER, ::llc::guiProcessInput(gui, input) != front);
	::llc::inputNextFrame(input);
	input.MouseCurrent.Position = {5, 5};
	input.MouseCurrent.ButtonState[0] = 1;
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_HIT_ORDER, ::llc::guiProcessInput(gui, input) != back);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_HIT_ORDER, gui.Controls.Children[root][1] != back);
	::llc::inputNextFrame(input);
	input.MouseCurrent.ButtonState[0] = 0;
	::llc::guiProcessInput(gui, input);
	::llc::inputNextFrame(input);
	input.MouseCurrent.Position = {15, 15};
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_HIT_ORDER, ::llc::guiProcessInput(gui, input) != back);
	rtrn 0;
}

sttc ::llc::err_t testGUIInputSequence(::llc::ATestError & errors) {
	::llc::SGUI gui = {};
	cnst ::llc::cid_t control = ::llc::controlCreate(gui);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_CREATE, control < 0, "Control result:%i.", control);
	gui.Controls.Placement[control].Area = {{10, 10}, {30, 20}};
	gui.Controls.Placement[control].Margin = gui.Controls.Placement[control].Border = {};
	gui.LastSize = {80, 60};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, gui.LastSize, true), "%s", "Input metrics failed.");
	::llc::SInput input = {};
	input.MouseCurrent.Position = {20, 20};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_INPUT_SEQUENCE, ::llc::guiProcessInput(gui, input) != control, "%s", "Initial hover failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_INPUT_SEQUENCE, false == gui.Controls.IsHovered(control) || gui.Controls.IsPressed(control) || gui.Controls.IsAction(control));
	::llc::inputNextFrame(input);
	input.MouseCurrent.ButtonState[0] = 1;
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_INPUT_SEQUENCE, ::llc::guiProcessInput(gui, input) != control, "%s", "Press failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_INPUT_SEQUENCE, false == gui.Controls.IsHovered(control) || false == gui.Controls.IsPressed(control) || gui.Controls.IsAction(control));
	::llc::inputNextFrame(input);
	input.MouseCurrent.Position = {70, 50};
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_INPUT_SEQUENCE, ::llc::guiProcessInput(gui, input) != control);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_INPUT_SEQUENCE, false == gui.Controls.IsHovered(control) || false == gui.Controls.IsPressed(control) || false == gui.Controls.IsDragging(control) || gui.Controls.IsAction(control));
	::llc::inputNextFrame(input);
	input.MouseCurrent.Position = {20, 20};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_INPUT_SEQUENCE, ::llc::guiProcessInput(gui, input) != control, "%s", "Held return failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_INPUT_SEQUENCE, false == gui.Controls.IsHovered(control) || false == gui.Controls.IsPressed(control) || gui.Controls.IsAction(control));
	::llc::inputNextFrame(input);
	input.MouseCurrent.ButtonState[0] = 0;
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_INPUT_SEQUENCE, ::llc::guiProcessInput(gui, input) != control, "%s", "Release failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_INPUT_SEQUENCE, false == gui.Controls.IsHovered(control) || gui.Controls.IsPressed(control) || gui.Controls.IsDragging(control) || gui.Controls.IsAction(control));
	::llc::inputNextFrame(input);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_INPUT_STABILITY, ::llc::guiProcessInput(gui, input) != control, "%s", "Action reset failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_INPUT_STABILITY, false == gui.Controls.IsHovered(control) || gui.Controls.IsPressed(control) || gui.Controls.IsAction(control));
	::llc::inputNextFrame(input);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_INPUT_STABILITY, ::llc::guiProcessInput(gui, input) != control, "%s", "Stable input failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_INPUT_STABILITY, gui.Controls.EventQueue.size());
	rtrn 0;
}

sttc ::llc::err_t testGUILayoutAndInput(::llc::ATestError & errors) {
	::llc::SGUI gui = {};
	cnst ::llc::cid_t parent = ::llc::controlCreate(gui);
	cnst ::llc::cid_t child = ::llc::controlCreateChild(gui, parent);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_CREATE, parent < 0 || child < 0, "Parent:%i child:%i.", parent, child);
	gui.Controls.Placement[parent].Area = {{10, 10}, {60, 40}};
	gui.Controls.Placement[parent].Margin = gui.Controls.Placement[parent].Border = {};
	gui.Controls.Placement[child].Area = {{20, 0}, {20, 20}};
	gui.Controls.Placement[child].Margin = gui.Controls.Placement[child].Border = {};
	gui.LastSize = {100, 80};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, gui.LastSize, true), "%s", "Hierarchy metrics failed.");
	cnst ::llc::n2s1_t parentOffset = {10, 10};
	cnst ::llc::n2s1_t childOffset = {30, 10};
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_METRICS, gui.Controls.Area[parent].Total.Global != gui.Controls.Placement[parent].Area);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_METRICS, gui.Controls.Area[child].Total.Global.Offset != childOffset);

	::llc::SInput input = {};
	input.MouseCurrent.Position = {15, 15};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_HOVER, 0 > ::llc::guiProcessInput(gui, input), "%s", "Hover failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_HOVER, false == gui.Controls.IsHovered(parent) || gui.Controls.IsHovered(child));
	input.MousePrevious = input.MouseCurrent;
	input.MouseCurrent.ButtonState[0] = 1;
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_PRESS, 0 > ::llc::guiProcessInput(gui, input), "%s", "Press failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_PRESS, false == gui.Controls.IsPressed(parent) || gui.Controls.IsAction(parent));
	input.MousePrevious = input.MouseCurrent;
	input.MouseCurrent.Position = {35, 15};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_CHILD_CROSSING, 0 > ::llc::guiProcessInput(gui, input), "%s", "Child crossing failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_CHILD_CROSSING, false == gui.Controls.IsPressed(parent) || false == gui.Controls.IsDragging(parent) || gui.Controls.IsHovered(child));
	input.MousePrevious = input.MouseCurrent;
	input.MouseCurrent.Position = {95, 75};
	::llc::err_t noHover;
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_NO_HOVER, (noHover = ::llc::guiProcessInput(gui, input)) < 0, "No-hover result:%i.", noHover);
	LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_NO_HOVER, noHover != parent, "Result:%i expected:%i.", noHover, parent);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_OUTSIDE_CAPTURE, false == gui.Controls.IsPressed(parent));
	input.MousePrevious = input.MouseCurrent;
	input.MouseCurrent.ButtonState[0] = 0;
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_OUTSIDE_RELEASE, 0 > ::llc::guiProcessInput(gui, input), "%s", "Outside release failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_OUTSIDE_RELEASE, gui.Controls.IsPressed(parent) || gui.Controls.IsAction(parent));

	gui.Controls.Placement[parent].Area.Offset = {50, 10};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_PENDING_METRICS, 0 > ::llc::controlMetricsInvalidate(gui, parent), "%s", "Pending invalidation failed.");
	input.MouseCurrent.Position = {15, 15};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_PENDING_METRICS, 0 > ::llc::guiProcessInput(gui, input), "%s", "Pending hit test failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_PENDING_METRICS, gui.Controls.Area[parent].Total.Global.Offset != parentOffset || gui.Controls.IsUpdated(parent));
	rtrn 0;
}

sttc ::llc::err_t testGUIDrawCore(::llc::ATestError & errors, ::llc::vcst_t outputFolder) {
	::llc::SGUI gui = {};
	cnst ::llc::cid_t parent = ::llc::controlCreate(gui);
	cnst ::llc::cid_t child = ::llc::controlCreateChild(gui, parent);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_CREATE, parent < 0 || child < 0, "Parent:%i child:%i.", parent, child);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_DRAW_PALETTE, 0 == gui.Colors || gui.Colors->Palettes.size() < ::llc::GUI_CONTROL_PALETTE_COUNT, "%s", "Default palettes missing.");
	for(::llc::cid_t control : {parent, child}) {
		gui.Controls.Draw[control].UseNewPalettes = true;
		gui.Controls.Draw[control].ColorMode = ::llc::GUI_COLOR_MODE_Flat;
		gui.Controls.Text[control].Text = {};
	}
	gui.Controls.Placement[parent].Area = {{2, 2}, {12, 10}};
	gui.Controls.Placement[parent].Margin = {};
	gui.Controls.Placement[parent].Border = {1, 1, 1, 1};
	gui.Controls.Placement[child].Area = {{3, 3}, {4, 3}};
	gui.Controls.Placement[child].Margin = gui.Controls.Placement[child].Border = {};
	::llc::img8bgra target = {};
	cnst ::llc::n2u2_t targetSize = {18, 14};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_DRAW, 0 > target.resize(targetSize), "%s", "Target resize failed.");
	stxp ::llc::GUI_CONTROL_FLAG states[] =
		{ {}, ::llc::GUI_CONTROL_FLAG_Hovered, ::llc::GUI_CONTROL_FLAG_Selected, ::llc::GUI_CONTROL_FLAG_Pressed, ::llc::GUI_CONTROL_FLAG_Disabled };
	stxp ::llc::GUI_CONTROL_PALETTE palettes[] =
		{ ::llc::GUI_CONTROL_PALETTE_NORMAL, ::llc::GUI_CONTROL_PALETTE_HOVER, ::llc::GUI_CONTROL_PALETTE_SELECTED, ::llc::GUI_CONTROL_PALETTE_PRESSED, ::llc::GUI_CONTROL_PALETTE_DISABLED };
	gui.Controls.SetHidden(child, true);
	for(::llc::u2_t iState = 0; iState < ::llc::size(states); ++iState) {
		target.View.fill({});
		gui.Controls.States[parent].Flag = states[iState];
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, target.metrics().u1(), false), "%s", "Pre-draw metrics failed.");
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_DRAW_PALETTE, 0 > ::llc::guiDraw(gui, target.View), "State:%u.", iState);
		cnst ::llc::bgra expected = gui.Colors->Palettes[gui.Controls.Draw[parent].Palettes[palettes[iState]]][::llc::UI_CONTROL_AREA_BACKGROUND];
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_DRAW_PALETTE, target.View[6][7] != expected, "State:%u.", iState);
		::llc::string folder;
		if_fail_fe(::llc::pathNameCompose(outputFolder, ::llc::get_value_namev(GUI_TEST_RESULT_DRAW_PALETTE), folder));
		if_fail_fe(::llc::pathCreate(folder));
		::llc::au0_t bytes;
		if_fail_fe(::llc::pngFileWrite(target.View, bytes));
		char name[64] = {};
		if_fail_fe(::llc::sprintf_s(name, "state_%u.png", iState));
		if_fail_fe(::llc::fileFromMemory(folder, name, bytes, false));
	}
	gui.Controls.States[parent].Flag = {};
	cnst ::llc::bgra untouched = {1, 2, 3, 4};
	target.View.fill(untouched);
	gui.Controls.Draw[parent].NoClient = true;
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, target.metrics().u1(), false), "%s", "Pre-draw metrics failed.");
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_DRAW_CLIENT, 0 > ::llc::guiDraw(gui, target.View), "%s", "Client suppression failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_DRAW_CLIENT, target.View[6][7] != untouched);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_DRAW_BORDER, target.View[2][7] == untouched);
	target.View.fill(untouched);
	gui.Controls.Draw[parent].NoClient = false;
	gui.Controls.Draw[parent].NoBorder = true;
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, target.metrics().u1(), false), "%s", "Pre-draw metrics failed.");
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_DRAW_BORDER, 0 > ::llc::guiDraw(gui, target.View), "%s", "Border suppression failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_DRAW_BORDER, target.View[2][7] != untouched);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_DRAW_CLIENT, target.View[6][7] == untouched);
	gui.Controls.Draw[parent].NoBorder = false;
	cnst ::llc::GUI_CONTROL_FLAG drawModes[] = {{}, ::llc::GUI_CONTROL_FLAG_DrawClient};
	cnst ::llc::GUI_CONTROL_FLAG savedMask = gui.Controls.States[parent].Mask;
	if_fail_fe((::llc::view<cnst ::llc::GUI_CONTROL_FLAG>{drawModes}).for_each([&](cnst ::llc::GUI_CONTROL_FLAG & mode) {
		gui.Controls.States[parent].Mask = ::llc::bit_clear(savedMask, ::llc::GUI_CONTROL_FLAG_DrawClient) | mode;
		target.View.fill(untouched);
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_DRAW_CLIENT, 0 > ::llc::guiDraw(gui, target.View), "Draw mask:%u.", (::llc::u2_t)mode);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_DRAW_CLIENT, (target.View[6][7] != untouched) != (0 != ::llc::bit_true(mode, ::llc::GUI_CONTROL_FLAG_DrawClient)), "Draw mask:%u.", (::llc::u2_t)mode);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_DRAW_BORDER, target.View[2][7] == untouched, "Draw mask:%u.", (::llc::u2_t)mode);
		rtrn 0;
	}));
	gui.Controls.States[parent].Mask = savedMask;
	gui.Controls.SetHidden(child, false);
	gui.Controls.Draw[child].Palettes[::llc::GUI_CONTROL_PALETTE_NORMAL] = gui.Colors->DefaultColors[::llc::GUI_CONTROL_PALETTE_HOVER];
	target.View.fill({});
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, target.metrics().u1(), false), "%s", "Pre-draw metrics failed.");
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_DRAW_ORDER, 0 > ::llc::guiDraw(gui, target.View), "%s", "Hierarchy drawing failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_DRAW_ORDER, target.View[6][6] != gui.Colors->Palettes[gui.Colors->DefaultColors[::llc::GUI_CONTROL_PALETTE_HOVER]][::llc::UI_CONTROL_AREA_BACKGROUND]);
	gui.Controls.SetHidden(child, true);
	gui.Controls.Placement[parent].Area = {{-4, -3}, {8, 7}};
	gui.Controls.Placement[parent].Margin = gui.Controls.Placement[parent].Border = {};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_DRAW_CLIP, 0 > ::llc::controlMetricsInvalidate(gui, parent), "%s", "Clip invalidation failed.");
	target.View.fill(untouched);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, target.metrics().u1(), false), "%s", "Pre-draw metrics failed.");
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_DRAW_CLIP, 0 > ::llc::guiDraw(gui, target.View), "%s", "Clipped drawing failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_DRAW_CLIP, target.View[0][0] == untouched || target.View[3][3] == untouched || target.View[3][4] != untouched || target.View[4][3] != untouched);
	rtrn 0;
}

sttc ::llc::err_t testGUIDrawText(::llc::ATestError & errors) {
	::llc::SGUI gui = {};
	cnst ::llc::cid_t control = ::llc::controlCreate(gui);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_CREATE, control < 0, "Control result:%i.", control);
	gui.Fonts.clear();
	::llc::po<::llc::SRasterFont> & fontDefault = gui.Fonts[gui.Fonts.push_back({})];
	::llc::po<::llc::SRasterFont> & fontEmpty = gui.Fonts[gui.Fonts.push_back({})];
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_TEXT_FONT, 0 > ::testGUITextFontCreate(fontDefault, {2, 2}) || 0 > ::testGUITextFontCreate(fontEmpty, {2, 2}), "%s", "GUI font creation failed.");
	cnst ::llc::u0_t character = 'A';
	cnst ::llc::n2u2_t cell = {(character % 16U) * 2U, (character / 16U) * 2U};
	fontDefault->Texture.View[(cell.y + 0U) * fontDefault->Texture.Pitch + cell.x + 0U] = true;
	fontDefault->Texture.View[(cell.y + 1U) * fontDefault->Texture.Pitch + cell.x + 1U] = true;
	gui.SelectedFont = 0;
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_TEXT_PALETTE, 0 == gui.Colors.create() || 0 > gui.Colors->Palettes.resize(::llc::GUI_CONTROL_PALETTE_COUNT), "%s", "Palette allocation failed.");
	cnst ::llc::bgra colors[] = {{11, 12, 13, 0xFF}, {21, 22, 23, 0xFF}, {31, 32, 33, 0xFF}, {41, 42, 43, 0xFF}, {51, 52, 53, 0xFF}, {61, 62, 63, 0xFF}, {71, 72, 73, 0xFF}, {81, 82, 83, 0xFF}, {91, 92, 93, 0xFF}, {101, 102, 103, 0xFF}};
	static_assert(::llc::size(colors) == ::llc::GUI_CONTROL_PALETTE_COUNT);
	for(::llc::u0_t iState = 0; iState < ::llc::GUI_CONTROL_PALETTE_COUNT; ++iState) {
		gui.Controls.Draw[control].Palettes[iState] = iState;
		gui.Colors->Palettes[iState][::llc::UI_CONTROL_AREA_TEXT_FACE] = colors[iState];
	}
	gui.Controls.Draw[control].UseNewPalettes = true;
	gui.Controls.Draw[control].NoClient = gui.Controls.Draw[control].NoBorder = true;
	gui.Controls.Placement[control].Area = {{2, 2}, {10, 8}};
	gui.Controls.Placement[control].Margin = gui.Controls.Placement[control].Border = {};
	gui.Controls.Text[control].Text = "A";
	::llc::img8bgra target = {};
	cnst ::llc::n2u2_t targetSize = {16, 12};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_TEXT_PALETTE, 0 > target.resize(targetSize), "%s", "Target allocation failed.");
	stxp ::llc::ALIGN alignments[] =
		{ ::llc::ALIGN_TOP_LEFT, ::llc::ALIGN_TOP_RIGHT, ::llc::ALIGN_BOTTOM_LEFT, ::llc::ALIGN_BOTTOM_RIGHT
		, ::llc::ALIGN_CENTER_TOP, ::llc::ALIGN_CENTER_BOTTOM, ::llc::ALIGN_CENTER_LEFT, ::llc::ALIGN_CENTER_RIGHT, ::llc::ALIGN_CENTER
		};
	for(::llc::u2_t iAlign = 0; iAlign < ::llc::size(alignments); ++iAlign) {
		gui.Controls.Text[control].Align = alignments[iAlign];
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_TEXT_ALIGN, 0 > ::llc::controlMetricsInvalidate(gui, control) || 0 > ::llc::guiUpdateMetrics(gui, target.metrics().u1(), true), "Alignment:%s.", ::llc::get_value_namep(alignments[iAlign]));
		::llc::rect2s1_t expected = {{}, {2, 2}};
		::llc::realignRectangle(gui.Controls.Area[control].Client.Global.Size.u2(), expected, expected, alignments[iAlign]);
		expected.Offset += gui.Controls.Area[control].Client.Global.Offset;
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_TEXT_ALIGN, gui.Controls.Area[control].Text != expected, "Alignment:%s.", ::llc::get_value_namep(alignments[iAlign]));
	}
	gui.Controls.Text[control].Align = ::llc::ALIGN_CENTER;
	stxp double dpiScales[] = {0.5, 1.0, 1.5};
	for(::llc::u2_t iScale = 0; iScale < ::llc::size(dpiScales); ++iScale) {
		gui.Zoom.DPI = {dpiScales[iScale], dpiScales[iScale]};
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_TEXT_ALIGN, 0 > ::llc::controlMetricsInvalidate(gui, control) || 0 > ::llc::guiUpdateMetrics(gui, target.metrics().u1(), true), "DPI:%f.", dpiScales[iScale]);
		::llc::rect2s1_t expected = {{}, fontDefault->CharSize.s1()};
		::llc::realignRectangle(gui.Controls.Area[control].Client.Global.Size.u2(), expected, expected, ::llc::ALIGN_CENTER);
		expected.Offset += gui.Controls.Area[control].Client.Global.Offset;
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_TEXT_ALIGN, gui.Controls.Area[control].Text != expected, "DPI:%f.", dpiScales[iScale]);
	}
	gui.Zoom.DPI = {1, 1};
	gui.Controls.Text[control].Align = ::llc::ALIGN_TOP_LEFT;
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_TEXT_ALIGN, 0 > ::llc::controlMetricsInvalidate(gui, control) || 0 > ::llc::guiUpdateMetrics(gui, target.metrics().u1(), true), "%s", "Final text metrics failed.");
	stxp ::llc::GUI_CONTROL_FLAG states[] = {{}, ::llc::GUI_CONTROL_FLAG_Hovered, ::llc::GUI_CONTROL_FLAG_Pressed, ::llc::GUI_CONTROL_FLAG_Selected, ::llc::GUI_CONTROL_FLAG_Disabled};
	stxp ::llc::GUI_CONTROL_PALETTE palettes[] = {::llc::GUI_CONTROL_PALETTE_NORMAL, ::llc::GUI_CONTROL_PALETTE_HOVER, ::llc::GUI_CONTROL_PALETTE_PRESSED, ::llc::GUI_CONTROL_PALETTE_SELECTED, ::llc::GUI_CONTROL_PALETTE_DISABLED};
	for(::llc::u2_t iState = 0; iState < ::llc::size(states); ++iState) {
		target.View.fill({});
		gui.Controls.States[control].Flag = states[iState];
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, target.metrics().u1(), false), "%s", "Pre-draw metrics failed.");
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_TEXT_PALETTE, 0 > ::llc::guiDraw(gui, target.View), "State:%u.", iState);
		cnst ::llc::n2u1_t offset = (states[iState] & (::llc::GUI_CONTROL_FLAG_Hovered | ::llc::GUI_CONTROL_FLAG_Pressed)) ? ::llc::n2u1_t{1, 1} : ::llc::n2u1_t{};
		cnst ::llc::n2u1_t pixel = gui.Controls.Area[control].Text.Offset.u1() + offset;
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_TEXT_PALETTE, target.View[pixel.y][pixel.x] != colors[palettes[iState]], "State:%u pixel:{%u,%u}.", iState, pixel.x, pixel.y);
		if(offset.x)
			LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_TEXT_STATE, target.View[pixel.y - 1U][pixel.x - 1U] != ::llc::bgra{}, "State:%u retained unshifted text.", iState);
	}
	target.View.fill({});
	gui.Controls.States[control].Flag = {};
	gui.Controls.Text[control].FontSelected = 1;
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, target.metrics().u1(), false), "%s", "Pre-draw metrics failed.");
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_TEXT_FONT, 0 > ::llc::guiDraw(gui, target.View), "%s", "Explicit font draw failed.");
	cnst ::llc::n2u1_t textOffset = gui.Controls.Area[control].Text.Offset.u1();
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_TEXT_FONT, target.View[textOffset.y][textOffset.x] != ::llc::bgra{});
	gui.Controls.Text[control].FontSelected = -1;
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, target.metrics().u1(), false), "%s", "Pre-draw metrics failed.");
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_TEXT_FONT, 0 > ::llc::guiDraw(gui, target.View), "%s", "Default font draw failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_TEXT_FONT, target.View[textOffset.y][textOffset.x] != colors[::llc::GUI_CONTROL_PALETTE_NORMAL]);
	rtrn 0;
}

sttc ::llc::err_t testGUIDrawImage(::llc::ATestError & errors) {
	::llc::SGUI gui = {};
	cnst ::llc::cid_t control = ::llc::controlCreate(gui);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_CREATE, control < 0, "Control result:%i.", control);
	gui.Controls.Draw[control].NoClient = gui.Controls.Draw[control].NoBorder = true;
	gui.Controls.Text[control].Text = {};
	gui.Controls.Placement[control].Area = {{2, 2}, {10, 8}};
	gui.Controls.Placement[control].Margin = gui.Controls.Placement[control].Border = {};
	::llc::img8bgra source = {};
	cnst ::llc::n2u2_t sourceSize = {2, 2};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_IMAGE_ALIGN, 0 > source.resize(sourceSize), "%s", "Source allocation failed.");
	cnst ::llc::bgra sourceColors[] = {{11, 12, 13, 0xFF}, {21, 22, 23, 0xFF}, {31, 32, 33, 0xFF}, {41, 42, 43, 0xFF}};
	cnst ::llc::bgra drawnColors [] = {{11, 12, 13, 0x00}, {21, 22, 23, 0x00}, {31, 32, 33, 0x00}, {41, 42, 43, 0x00}};
	for(::llc::u2_t iColor = 0; iColor < ::llc::size(sourceColors); ++iColor)
		source.Texels[iColor] = sourceColors[iColor];
	gui.Controls.Images[control].Image = source.View;
	::llc::img8bgra target = {};
	cnst ::llc::n2u2_t targetSize = {16, 12};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_IMAGE_ALIGN, 0 > target.resize(targetSize), "%s", "Target allocation failed.");
	stxp ::llc::ALIGN alignments[] =
		{ ::llc::ALIGN_TOP_LEFT, ::llc::ALIGN_TOP_RIGHT, ::llc::ALIGN_BOTTOM_LEFT, ::llc::ALIGN_BOTTOM_RIGHT
		, ::llc::ALIGN_CENTER_TOP, ::llc::ALIGN_CENTER_BOTTOM, ::llc::ALIGN_CENTER_LEFT, ::llc::ALIGN_CENTER_RIGHT, ::llc::ALIGN_CENTER
		};
	for(::llc::u2_t iAlign = 0; iAlign < ::llc::size(alignments); ++iAlign) {
		target.View.fill({});
		gui.Controls.Images[control].ImageAlign = alignments[iAlign];
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, target.metrics().u1(), false), "%s", "Pre-draw metrics failed.");
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_IMAGE_ALIGN, 0 > ::llc::guiDraw(gui, target.View), "Alignment:%s.", ::llc::get_value_namep(alignments[iAlign]));
		::llc::rect2s1_t expected = {{}, sourceSize.s1()};
		::llc::realignRectangle(gui.Controls.Area[control].Client.Global.Size, expected, expected, alignments[iAlign]);
		expected.Offset += gui.Controls.Area[control].Client.Global.Offset;
		cnst ::llc::bgra actualTopLeft = target.View[expected.Offset.y][expected.Offset.x];
		cnst ::llc::bgra actualBottomRight = target.View[expected.Limit().y - 1][expected.Limit().x - 1];
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_IMAGE_ALIGN, actualTopLeft != drawnColors[0], "Alignment:%s top-left:{%u,%u,%u} at {%i,%i}.", ::llc::get_value_namep(alignments[iAlign]), actualTopLeft.b, actualTopLeft.g, actualTopLeft.r, expected.Offset.x, expected.Offset.y);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_IMAGE_ALIGN, actualBottomRight != drawnColors[3], "Alignment:%s bottom-right:{%u,%u,%u} at {%i,%i}.", ::llc::get_value_namep(alignments[iAlign]), actualBottomRight.b, actualBottomRight.g, actualBottomRight.r, expected.Limit().x - 1, expected.Limit().y - 1);
	}
	gui.Controls.Images[control].ImageAlign = ::llc::ALIGN_TOP_LEFT;
	gui.Controls.Images[control].ImageOffset = {1, 0};
	target.View.fill({});
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, target.metrics().u1(), false), "%s", "Pre-draw metrics failed.");
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_IMAGE_OFFSET, 0 > ::llc::guiDraw(gui, target.View), "%s", "Offset draw failed.");
	cnst ::llc::n2s1_t imageOrigin = gui.Controls.Area[control].Client.Global.Offset;
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_IMAGE_OFFSET, target.View[imageOrigin.y][imageOrigin.x] != drawnColors[1]);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_IMAGE_OFFSET, target.View[imageOrigin.y][imageOrigin.x + 1] != ::llc::bgra{});
	gui.Controls.Images[control].ImageOffset = {};
	gui.Controls.States[control].Flag = ::llc::GUI_CONTROL_FLAG_Hovered;
	target.View.fill({});
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, target.metrics().u1(), false), "%s", "Pre-draw metrics failed.");
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_IMAGE_STATE, 0 > ::llc::guiDraw(gui, target.View), "%s", "Hovered draw failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_IMAGE_STATE, target.View[imageOrigin.y][imageOrigin.x] != ::llc::bgra{} || target.View[imageOrigin.y + 1][imageOrigin.x + 1] != drawnColors[0]);
	gui.Controls.States[control].Flag = {};
	gui.Controls.Images[control].ImageInvertY = true;
	target.View.fill({});
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, target.metrics().u1(), false), "%s", "Pre-draw metrics failed.");
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_IMAGE_INVERT, 0 > ::llc::guiDraw(gui, target.View), "%s", "Inverted draw failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_IMAGE_INVERT, target.View[imageOrigin.y][imageOrigin.x] != drawnColors[2] || target.View[imageOrigin.y + 1][imageOrigin.x + 1] != drawnColors[1]);
	gui.Controls.Images[control].ImageInvertY = false;
	gui.Controls.Placement[control].Area = {{-1, -1}, {2, 2}};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_IMAGE_CLIP, 0 > ::llc::controlMetricsInvalidate(gui, control), "%s", "Clip invalidation failed.");
	target.View.fill({});
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, target.metrics().u1(), false), "%s", "Pre-draw metrics failed.");
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_IMAGE_CLIP, 0 > ::llc::guiDraw(gui, target.View), "%s", "Clipped draw failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_IMAGE_CLIP, target.View[0][0] != drawnColors[3] || target.View[0][1] != ::llc::bgra{} || target.View[1][0] != ::llc::bgra{});
	rtrn 0;
}

sttc ::llc::err_t testGUIVirtualKeyboard(::llc::ATestError & errors) {
	::llc::SGUI gui = {};
	::llc::SVirtualKeyboard keyboard = {};
	cnst ::llc::u1_t keys[] = {'A', 'B', 'C', 'D', 'E'};
	cnst ::llc::n2u1_t keySize = {10, 12};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_KEYBOARD_SETUP, 0 > ::llc::virtualKeyboardSetup(gui, keyboard, 2, keySize, keys), "%s", "Keyboard setup failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_KEYBOARD_SETUP, keyboard.IdRoot < 0 || keyboard.Characters.size() != ::llc::size(keys) || keyboard.Commands.size() != 8);
	cnst ::llc::SControlPlacement & rootPlacement = gui.Controls.Placement[keyboard.IdRoot];
	cnst ::llc::n2s1_t rootSizeExpected = {112, 164};
	cnst ::llc::rectu1_t borderExpected = {1, 1, 1, 1};
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_KEYBOARD_GEOMETRY, rootPlacement.Area.Size != rootSizeExpected || rootPlacement.Align != ::llc::ALIGN_CENTER_BOTTOM);
	for(::llc::u2_t iKey = 0; iKey < keyboard.Characters.size(); ++iKey) {
		cnst ::llc::cid_t idControl = keyboard.Characters[iKey].IdControl;
		cnst ::llc::SControlPlacement & placement = gui.Controls.Placement[idControl];
		cnst ::llc::n2s1_t expectedOffset = {(::llc::s1_t)((iKey % 2U) * keySize.x), (::llc::s1_t)((iKey / 2U) * keySize.y)};
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_KEYBOARD_GEOMETRY, gui.Controls.States[idControl].Parent != keyboard.IdRoot || placement.Area.Offset != expectedOffset || placement.Area.Size != keySize.s1() || placement.Border != borderExpected, "Character:%u control:%i.", iKey, idControl);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_KEYBOARD_LABEL, gui.Controls.Text[idControl].Text.size() != 1 || gui.Controls.Text[idControl].Text[0] != (::llc::sc_t)keys[iKey] || gui.Controls.Text[idControl].Align != ::llc::ALIGN_CENTER, "Character:%u control:%i.", iKey, idControl);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_KEYBOARD_EVENT, keyboard.Characters[iKey].Character != keys[iKey], "Character:%u value:%u.", iKey, keyboard.Characters[iKey].Character);
	}
	stxp ::llc::SYSTEM_KEY commands[] =
		{ ::llc::SYSTEM_KEY_Escape, ::llc::SYSTEM_KEY_Enter, ::llc::SYSTEM_KEY_Backspace, ::llc::SYSTEM_KEY_Clear
		, ::llc::SYSTEM_KEY_Left, ::llc::SYSTEM_KEY_Right, ::llc::SYSTEM_KEY_Up, ::llc::SYSTEM_KEY_Down
		};
	::llc::TQueueSystemEvent events = {};
	for(::llc::u2_t iCommand = 0; iCommand < keyboard.Commands.size(); ++iCommand) {
		cnst ::llc::cid_t idControl = keyboard.Commands[iCommand].IdControl;
		cnst ::llc::SControlPlacement & placement = gui.Controls.Placement[idControl];
		cnst ::llc::n2s1_t commandSizeExpected = {88, 20};
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_KEYBOARD_GEOMETRY, gui.Controls.States[idControl].Parent != keyboard.IdRoot || placement.Area.Offset.y != (::llc::s1_t)(iCommand * 20U) || placement.Area.Size != commandSizeExpected || placement.Align != ::llc::ALIGN_TOP_RIGHT || placement.Border != borderExpected, "Command:%u control:%i.", iCommand, idControl);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_KEYBOARD_LABEL, gui.Controls.Text[idControl].Text != ::llc::get_value_label(commands[iCommand]) || gui.Controls.Text[idControl].Align != ::llc::ALIGN_CENTER, "Command:%u control:%i.", iCommand, idControl);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_KEYBOARD_COMMAND, keyboard.Commands[iCommand].Key != commands[iCommand], "Command:%u key:%u.", iCommand, (::llc::u2_t)keyboard.Commands[iCommand].Key);
		cnst ::llc::u2_t eventIndex = events.size();
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_KEYBOARD_COMMAND, 1 != ::llc::virtualKeyboardHandleEvent(keyboard, idControl, events), "Command:%u.", iCommand);
		::llc::u0_t key = {};
		::llc::err_t extractResult;
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_KEYBOARD_COMMAND, ::llc::failed((extractResult = ::llc::eventExtractAndHandle<::llc::EVENT_KEYBOARD>(*events[eventIndex], [&key](cnst ::llc::SEView<::llc::EVENT_KEYBOARD> & eventView) {
			if(eventView.Type != ::llc::EVENT_KEYBOARD_Down) rtrn -1;
			::llc::vcu0_t payload = eventView.Data;
			rtrn ::llc::loadPOD(payload, key);
		}))) || key != (::llc::u0_t)commands[iCommand], "Command:%u payload:%u.", iCommand, key);
	}
	cnst ::llc::u2_t eventCount = events.size();
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_KEYBOARD_EVENT, 0 != ::llc::virtualKeyboardHandleEvent(keyboard, keyboard.IdRoot, events) || events.size() != eventCount);

	gui.Controls.Placement[keyboard.IdRoot].Align = ::llc::ALIGN_TOP_LEFT;
	gui.Controls.Placement[keyboard.IdRoot].Area.Offset = {5, 7};
	cnst ::llc::n2u1_t targetSize = {300, 220};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_KEYBOARD_MOVE, 0 > ::llc::controlMetricsInvalidate(gui, keyboard.IdRoot) || 0 > ::llc::guiUpdateMetrics(gui, targetSize, true), "%s", "Initial keyboard metrics failed.");
	cnst ::llc::n2s1_t childOrigin = gui.Controls.Area[keyboard.Characters[0].IdControl].Total.Global.Offset;
	cnst ::llc::n2s1_t movement = {11, 13};
	gui.Controls.Placement[keyboard.IdRoot].Area.Offset += movement;
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_KEYBOARD_MOVE, 0 > ::llc::controlMetricsInvalidate(gui, keyboard.IdRoot) || 0 > ::llc::guiUpdateMetrics(gui, targetSize, true), "%s", "Moved keyboard metrics failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_KEYBOARD_MOVE, gui.Controls.Area[keyboard.Characters[0].IdControl].Total.Global.Offset != childOrigin + movement);

	cnst ::llc::cid_t idKey = keyboard.Characters[0].IdControl;
	cnst ::llc::rect2s1_t keyArea = gui.Controls.Area[idKey].Total.Global;
	::llc::SInput input = {};
	input.MouseCurrent.Position = keyArea.Offset + ::llc::n2s1_t{1, 1};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_KEYBOARD_INPUT, ::llc::guiProcessInput(gui, input) != idKey, "%s", "Key hover failed.");
	::llc::inputNextFrame(input);
	input.MouseCurrent.ButtonState[0] = 1;
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_KEYBOARD_INPUT, ::llc::guiProcessInput(gui, input) != idKey, "%s", "Key press failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_KEYBOARD_INPUT, false == gui.Controls.IsPressed(idKey) || gui.Controls.IsAction(idKey));
	::llc::inputNextFrame(input);
	input.MouseCurrent.ButtonState[0] = 0;
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_KEYBOARD_INPUT, ::llc::guiProcessInput(gui, input) != idKey, "%s", "Key release failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_KEYBOARD_INPUT, gui.Controls.IsPressed(idKey) || false == gui.Controls.IsAction(idKey));
	::llc::acid processable = {idKey};
	::llc::TQueueSystemEvent inputEvents = {};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_KEYBOARD_INPUT, 1 != ::llc::guiProcessControls(gui, processable, [&keyboard, &inputEvents](::llc::cid_t iControl) { rtrn ::llc::virtualKeyboardHandleEvent(keyboard, iControl, inputEvents); }), "%s", "Key action dispatch failed.");
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_KEYBOARD_EVENT, inputEvents.size() != 1, "Event count:%u.", inputEvents.size());
	::llc::u2_t character = {};
	::llc::err_t extractResult;
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_KEYBOARD_EVENT, ::llc::failed((extractResult = ::llc::eventExtractAndHandle<::llc::EVENT_TEXT>(*inputEvents[0], [&character](cnst ::llc::SEView<::llc::EVENT_TEXT> & eventView) {
		if(eventView.Type != ::llc::EVENT_TEXT_Char) rtrn -1;
		::llc::vcu0_t payload = eventView.Data;
		rtrn ::llc::loadPOD(payload, character);
	}))) || character != keys[0]);
	rtrn 0;
}

sttc ::llc::err_t testGUIDraw(::llc::ATestError & errors) {
	::llc::SGUI gui = {};
	cnst ::llc::cid_t control = ::llc::controlCreate(gui);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_CREATE, control < 0, "Control result:%i.", control);
	gui.Controls.Placement[control].Area = {{4, 4}, {20, 16}};
	::llc::img8bgra target = {};
	cnst ::llc::n2u2_t targetSize = {32, 24};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_DRAW, 0 > target.resize(targetSize), "%s", "Target resize failed.");
	for(::llc::u2_t y = 0; y < target.View.metrics().y; ++y)
		for(::llc::u2_t x = 0; x < target.View.metrics().x; ++x)
			target.View[y][x] = {};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, target.metrics().u1(), false), "%s", "Pre-draw metrics failed.");
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_DRAW, 0 > ::llc::guiDraw(gui, target.View), "%s", "GUI draw failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_DRAW, target.View[8][8] == ::llc::bgra{});
	for(::llc::u2_t y = 0; y < target.View.metrics().y; ++y)
		for(::llc::u2_t x = 0; x < target.View.metrics().x; ++x)
			target.View[y][x] = {};
	gui.Controls.SetHidden(control, true);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, target.metrics().u1(), false), "%s", "Pre-draw metrics failed.");
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_HIDDEN_DRAW, 0 > ::llc::guiDraw(gui, target.View), "%s", "Hidden draw failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_HIDDEN_DRAW, target.View[8][8] != ::llc::bgra{});
	rtrn 0;
}

sttc ::llc::err_t testGUIComponents(::llc::ATestError & errors) {
	::llc::SGUI			gui			= {};
	::llc::SInputBox	inputBox	= {};
	LLC_TEST_REQUIREF	(errors, GUI_TEST_RESULT_INPUTBOX, 0 > ::llc::inputBoxCreate(inputBox, gui), "%s", "Input box creation failed.");
	LLC_TEST_CHECK		(errors, GUI_TEST_RESULT_INPUTBOX, gui.Controls.States[inputBox.IdText].Parent != inputBox.IdRoot || gui.Controls.States[inputBox.VirtualKeyboard.IdRoot].Parent != inputBox.IdRoot);
	LLC_TEST_CHECK		(errors, GUI_TEST_RESULT_INPUTBOX, false == gui.Controls.IsHidden(inputBox.IdRoot));
	LLC_TEST_REQUIREF	(errors, GUI_TEST_RESULT_INPUTBOX, 0 > inputBox.SetText(gui, "TEST"), "%s", "Input text failed.");
	LLC_TEST_CHECK		(errors, GUI_TEST_RESULT_INPUTBOX, inputBox.Text != "TEST");
	LLC_TEST_CHECK		(errors, GUI_TEST_RESULT_INPUTBOX, 1 != inputBox.Edit(gui, true) || gui.Controls.IsHidden(inputBox.IdRoot));

	::llc::SViewport	viewport = {};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_VIEWPORT, 0 > ::llc::viewportInitialize(gui, viewport), "%s", "Viewport initialization failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_VIEWPORT, viewport.IdControl < 0 || viewport.IdControls.size() != ::llc::VIEWPORT_CONTROL_COUNT);
	for(::llc::u2_t iControl = 0; iControl < viewport.IdControls.size(); ++iControl)
		LLC_TEST_CHECK(errors, GUI_TEST_RESULT_VIEWPORT, gui.Controls.States[viewport.IdControls[iControl]].Parent != viewport.IdControl);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_VIEWPORT, gui.Controls.Placement[viewport.IdControls[::llc::VIEWPORT_CONTROL_RESIZE_BOTTOM_RIGHT]].Align != ::llc::ALIGN_BOTTOM_RIGHT);

	rtrn 0;
}

sttc ::llc::err_t testGUIViewportOperations(::llc::ATestError & errors) {
	::llc::SGUI						gui					= {};
	cnst ::llc::cid_t				idParent				= ::llc::controlCreate(gui);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_VIEWPORT_ACTIVATE, idParent < 0, "Parent result:%i.", idParent);
	::llc::astatic<::llc::SViewport, 2>	viewports				= {};
	for(::llc::u0_t iViewport = 0; iViewport < viewports.size(); ++iViewport) {
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_VIEWPORT, 0 > ::llc::viewportInitialize(gui, viewports[iViewport]), "Viewport:%u initialization failed.", iViewport);
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_VIEWPORT_ACTIVATE, 0 > ::llc::controlSetParent(gui, viewports[iViewport].IdControl, idParent), "Viewport:%u parent assignment failed.", iViewport);
	}

	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_VIEWPORT_PRESS, ::llc::viewportIsPressed(gui, viewports[0]));
	cnst ::llc::cid_t pressedControls[] =
		{ viewports[0].IdControl
		, viewports[0].IdControls[::llc::VIEWPORT_CONTROL_TITLE]
		, viewports[0].IdControls[::llc::VIEWPORT_CONTROL_TARGET]
		};
	for(::llc::u0_t iControl = 0; iControl < ::llc::size(pressedControls); ++iControl) {
		gui.Controls.SetPressed(pressedControls[iControl], true);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_VIEWPORT_PRESS, false == ::llc::viewportIsPressed(gui, viewports[0]), "Control:%u id:%i.", iControl, pressedControls[iControl]);
		gui.Controls.SetPressed(pressedControls[iControl], false);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_VIEWPORT_PRESS, ::llc::viewportIsPressed(gui, viewports[0]), "Released control:%u id:%i.", iControl, pressedControls[iControl]);
	}

	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_VIEWPORT_ACTIVATE, 0 > ::llc::viewportActivate(gui, idParent, viewports, 0), "%s", "Viewport activation failed.");
	cnst ::llc::acid & parentChildren = gui.Controls.Children[idParent];
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_VIEWPORT_ACTIVATE, parentChildren.size() != viewports.size() || parentChildren[parentChildren.size() - 1] != viewports[0].IdControl);
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_VIEWPORT_ACTIVATE, false == gui.Controls.IsSelected(viewports[0].IdControl) || false == gui.Controls.IsSelected(viewports[0].IdControls[::llc::VIEWPORT_CONTROL_TITLE]));
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_VIEWPORT_ACTIVATE, gui.Controls.IsSelected(viewports[1].IdControl) || gui.Controls.IsSelected(viewports[1].IdControls[::llc::VIEWPORT_CONTROL_TITLE]));
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_VIEWPORT_ACTIVATE, 0 <= ::llc::viewportActivate(gui, idParent, viewports, (::llc::u0_t)viewports.size()));

	cnst ::llc::cid_t foldClient = viewports[0].IdControls[::llc::VIEWPORT_CONTROL_TARGET];
	cnst ::llc::GUI_CONTROL_FLAG savedMask = gui.Controls.States[foldClient].Mask;
	gui.Controls.States[foldClient].Mask = ::llc::bit_clear(savedMask, ::llc::GUI_CONTROL_FLAG_Hidden);
	cnst ::llc::n2s1_t beforeMaskedFold = gui.Controls.Placement[viewports[0].IdControl].Area.Size;
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_VIEWPORT_FOLD, 0 > ::llc::viewportFold(gui, viewports[0]), "%s", "Masked fold failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_VIEWPORT_FOLD, gui.Controls.IsHidden(foldClient) || gui.Controls.Placement[viewports[0].IdControl].Area.Size != beforeMaskedFold);
	gui.Controls.States[foldClient].Mask = savedMask;
	cnst ::llc::n2s1_t unfoldedExpected = {320, 200};
	cnst ::llc::n2s1_t foldedExpected = {320, 30};
	gui.Controls.Placement[viewports[0].IdControl].Area.Size = unfoldedExpected;
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_VIEWPORT_FOLD, 0 > ::llc::viewportFold(gui, viewports[0]), "%s", "Viewport fold failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_VIEWPORT_FOLD, viewports[0].UnfoldedSize != unfoldedExpected || gui.Controls.Placement[viewports[0].IdControl].Area.Size != foldedExpected || false == gui.Controls.IsHidden(viewports[0].IdControls[::llc::VIEWPORT_CONTROL_TARGET]));
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_VIEWPORT_FOLD, 0 > ::llc::viewportFold(gui, viewports[0]), "%s", "Viewport restore failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_VIEWPORT_FOLD, gui.Controls.Placement[viewports[0].IdControl].Area.Size != unfoldedExpected || gui.Controls.IsHidden(viewports[0].IdControls[::llc::VIEWPORT_CONTROL_TARGET]));
	::llc::SViewport & viewport = viewports[0];
	cnst ::llc::cid_t target = viewport.IdControls[::llc::VIEWPORT_CONTROL_TARGET];
	cnst ::llc::cid_t title = viewport.IdControls[::llc::VIEWPORT_CONTROL_TITLE];
	gui.LastSize = {800,600};
	::llc::SInput dragInput = {};
	dragInput.MouseCurrent.Position = {32, 24};
	dragInput.MouseCurrent.ButtonState[0] = dragInput.MousePrevious.ButtonState[0] = 1;
	gui.Zoom.DPI = {2, 2};
	gui.Zoom.ZoomLevel = 2;
	cnst ::llc::n2s1_t offsetDeltas[] = {{8,0}, {0,6}, {}, {}, {8,6}, {0,6}, {8,0}, {}};
	cnst ::llc::n2s1_t sizeDeltas[] = {{-8,0}, {0,-6}, {8,0}, {0,6}, {-8,-6}, {8,-6}, {-8,6}, {8,6}};
	if_fail_fe((::llc::view<cnst ::llc::n2s1_t>{sizeDeltas}).enumerate([&](::llc::u2_t iGrip, cnst ::llc::n2s1_t & sizeDelta) {
		gui.Controls.Placement[viewport.IdControl].Area = {{50,60}, {120,110}};
		gui.Controls.Placement[target].Area.Size = {100,80};
		viewport.UnfoldedSize = {120,110};
		gui.Controls.SetDragging(viewport.IdControls[iGrip], true);
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_VIEWPORT, 0 > ::llc::guiProcessInput(gui, dragInput), "Grip:%u core input failed.", iGrip);
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_VIEWPORT, 0 > ::llc::viewportUpdate(gui, dragInput, viewport), "Grip:%u update failed.", iGrip);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_VIEWPORT, gui.Controls.Placement[viewport.IdControl].Area.Offset != ::llc::n2s1_t(50 + offsetDeltas[iGrip].x, 60 + offsetDeltas[iGrip].y), "Grip:%u offset.", iGrip);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_VIEWPORT, gui.Controls.Placement[target].Area.Size != ::llc::n2s1_t(100 + sizeDelta.x, 80 + sizeDelta.y), "Grip:%u client size.", iGrip);
		LLC_TEST_CHECKF(errors, GUI_TEST_RESULT_VIEWPORT, gui.Controls.Placement[viewport.IdControl].Area.Size != ::llc::n2s1_t(120 + sizeDelta.x, 110 + sizeDelta.y) || viewport.UnfoldedSize != gui.Controls.Placement[viewport.IdControl].Area.Size, "Grip:%u root/restored size.", iGrip);
		gui.Controls.SetDragging(viewport.IdControls[iGrip], false);
		rtrn 0;
	}));
	gui.Controls.Placement[viewport.IdControl].Area.Offset = {50,60};
	gui.Controls.SetDragging(title, true);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_VIEWPORT, 0 > ::llc::guiProcessInput(gui, dragInput), "%s", "Title core input failed.");
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_VIEWPORT, 0 > ::llc::viewportUpdate(gui, dragInput, viewport), "%s", "Title drag failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_VIEWPORT, gui.Controls.Placement[viewport.IdControl].Area.Offset != ::llc::n2s1_t(58,66));
	gui.Controls.States[title].Mask = ::llc::bit_clear(gui.Controls.States[title].Mask, ::llc::GUI_CONTROL_FLAG_Dragging);
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_VIEWPORT, 0 > ::llc::guiProcessInput(gui, dragInput), "%s", "Masked title drag failed.");
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_VIEWPORT, gui.Controls.Placement[viewport.IdControl].Area.Offset != ::llc::n2s1_t(58,66));
	gui.Controls.States[title].Mask = ::llc::bit_set(gui.Controls.States[title].Mask, ::llc::GUI_CONTROL_FLAG_Dragging);
	cnst ::llc::cid_t root = viewport.IdControl;
	gui.Controls.Placement[root].Align = ::llc::ALIGN_BOTTOM_RIGHT;
	gui.Controls.Placement[root].Area = {{50,60}, {120,110}};
	if_fail_fe(::llc::guiProcessInput(gui, dragInput));
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_VIEWPORT, gui.Controls.Placement[root].Area.Offset != ::llc::n2s1_t(42,54) || gui.Controls.Placement[root].Area.Size != ::llc::n2s1_t(120,110));
	gui.Controls.Placement[root].Align = ::llc::ALIGN_CENTER;
	gui.Controls.Constraints[title].LockToControl = {root, -1, -1, -1};
	gui.Controls.Placement[root].Area = {{50,60}, {121,111}};
	dragInput.MouseCurrent.Position = {12,0};
	if_fail_fe(::llc::guiProcessInput(gui, dragInput));
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_VIEWPORT, gui.Controls.Placement[root].Area.Offset != ::llc::n2s1_t(52,60) || gui.Controls.Placement[root].Area.Size != ::llc::n2s1_t(118,111));
	gui.Controls.Placement[root].Align = ::llc::ALIGN_TOP_LEFT;
	gui.Controls.Placement[root].Area = {{50,60}, {120,110}};
	gui.Controls.Constraints[root].SizeMinMax = {{20,30}, {140,130}};
	gui.Controls.Constraints[title].LockToControl = {root, root, -1, -1};
	dragInput.MouseCurrent.Position = {800,800};
	if_fail_fe(::llc::guiProcessInput(gui, dragInput));
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_VIEWPORT, gui.Controls.Placement[root].Area.Offset != ::llc::n2s1_t(150,140) || gui.Controls.Placement[root].Area.Size != ::llc::n2s1_t(20,30));
	gui.Controls.Constraints[title].LockToControl = {-1, -1, root, root};
	if_fail_fe(::llc::guiProcessInput(gui, dragInput));
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_VIEWPORT, gui.Controls.Placement[root].Area.Offset != ::llc::n2s1_t(150,140) || gui.Controls.Placement[root].Area.Size != ::llc::n2s1_t(140,130));
	cnst ::llc::cid_t other = viewports[1].IdControl;
	gui.Controls.Placement[root].Area = {{50,60}, {120,110}};
	gui.Controls.Placement[other].Area = {{200,210}, {180,190}};
	gui.Controls.Constraints[title].LockToControl = {root, other, root, other};
	dragInput.MouseCurrent.Position = {32,24};
	if_fail_fe(::llc::guiProcessInput(gui, dragInput));
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_VIEWPORT, gui.Controls.Placement[root].Area.Offset != ::llc::n2s1_t(58,60) || gui.Controls.Placement[root].Area.Size != ::llc::n2s1_t(120,110));
	LLC_TEST_CHECK(errors, GUI_TEST_RESULT_VIEWPORT, gui.Controls.Placement[other].Area.Offset != ::llc::n2s1_t(200,216) || gui.Controls.Placement[other].Area.Size != ::llc::n2s1_t(180,190));
	rtrn 0;
}

sttc ::llc::err_t testGUIVisualScene(::llc::ATestError & errors, ::llc::vcst_t outputFolder) {
	::llc::SGUI gui = {};
	stxp ::llc::vcst_t labels[] = {"Normal", "Hovered", "Selected", "Pressed", "Disabled"};
	stxp ::llc::GUI_CONTROL_FLAG states[] = {{}, ::llc::GUI_CONTROL_FLAG_Hovered, ::llc::GUI_CONTROL_FLAG_Selected, ::llc::GUI_CONTROL_FLAG_Pressed, ::llc::GUI_CONTROL_FLAG_Disabled};
	for(::llc::u2_t iState = 0; iState < ::llc::size(states); ++iState) {
		cnst ::llc::cid_t control = ::llc::controlCreate(gui);
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_CREATE, control < 0, "Visual state:%u.", iState);
		gui.Controls.Placement[control].Area = {{(::llc::s1_t)(20 + 184 * iState), 64}, {176, 160}};
		gui.Controls.Text[control].Text = labels[iState];
		gui.Controls.Text[control].Align = ::llc::ALIGN_CENTER;
		gui.Controls.States[control].Flag = states[iState];
	}
	cnst ::llc::cid_t panel = ::llc::controlCreate(gui);
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_CREATE, panel < 0);
	gui.Controls.Placement[panel].Area = {{20, 250}, {912, 330}};
	gui.Controls.Text[panel].Text = "Nested controls - production palette and font";
	gui.Controls.Text[panel].Align = ::llc::ALIGN_CENTER_TOP;
	stxp ::llc::vcst_t childLabels[] = {"Top-left text", "Centered text", "Bottom-right text"};
	stxp ::llc::ALIGN childAlignments[] = {::llc::ALIGN_TOP_LEFT, ::llc::ALIGN_CENTER, ::llc::ALIGN_BOTTOM_RIGHT};
	for(::llc::u2_t iChild = 0; iChild < ::llc::size(childLabels); ++iChild) {
		cnst ::llc::cid_t child = ::llc::controlCreateChild(gui, panel);
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_CREATE, child < 0, "Visual child:%u.", iChild);
		gui.Controls.Placement[child].Area = {{(::llc::s1_t)(16 + 292 * iChild), 64}, {280, 220}};
		gui.Controls.Text[child].Text = childLabels[iChild];
		gui.Controls.Text[child].Align = childAlignments[iChild];
	}
	for(::llc::u2_t iControl = 0; iControl < gui.Controls.Placement.size(); ++iControl) {
		gui.Controls.Placement[iControl].Margin = {4, 4, 4, 4};
		gui.Controls.Placement[iControl].Border = {6, 6, 6, 6};
		gui.Controls.Draw[iControl].UseNewPalettes = true;
		gui.Controls.Draw[iControl].ColorMode = ::llc::GUI_COLOR_MODE_Default;
	}
	cnst ::llc::cid_t title = ::llc::controlCreate(gui);
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_CREATE, title < 0);
	gui.Controls.Placement[title].Area = {{20, 16}, {912, 32}};
	gui.Controls.Placement[title].Margin = gui.Controls.Placement[title].Border = {};
	gui.Controls.Draw[title].UseNewPalettes = true;
	gui.Controls.Draw[title].NoClient = gui.Controls.Draw[title].NoBorder = true;
	gui.Controls.Text[title].Align = ::llc::ALIGN_CENTER;
	::llc::img8bgra target;
	if_fail_fe(target.resize(::llc::n2u2_t{960, 600}));
	::llc::string folder;
	if_fail_fe(::llc::pathNameCompose(outputFolder, ::llc::get_value_namev(GUI_TEST_RESULT_DRAW), folder));
	if_fail_fe(::llc::pathCreate(folder));
	stxp ::llc::GUI_COLOR_MODE modes[] = {::llc::GUI_COLOR_MODE_Flat, ::llc::GUI_COLOR_MODE_3D};
	stxp ::llc::vcst_t titles[] = {"GUI default palettes - Flat", "GUI default palettes - 3D"};
	stxp ::llc::vcst_t files[] = {"flat.png", "3d.png"};
	for(::llc::u2_t iMode = 0; iMode < ::llc::size(modes); ++iMode) {
		gui.ColorModeDefault = modes[iMode];
		if_fail_fe(::llc::controlTextSet(gui, title, titles[iMode]));
		if_fail_fe(target.View.fill({32, 32, 32, 255}));
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_METRICS, 0 > ::llc::guiUpdateMetrics(gui, target.metrics().u1(), true), "Visual mode:%u.", iMode);
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_DRAW, 0 > ::llc::guiDraw(gui, target.View), "Visual mode:%u.", iMode);
		::llc::au0_t bytes;
		if_fail_fe(::llc::pngFileWrite(target.View, bytes));
		if_fail_fe(::llc::fileFromMemory(folder, files[iMode], bytes, false));
	}
	rtrn 0;
}

sttc ::llc::err_t testGUIControlJSON(::llc::ATestError & errors) {
	::llc::SControlState state = {};
	::llc::asc_t output;
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_JSON_CONTROL, 0 > ::llc::json(state, output));
	::llc::vcst_t actual = {output.begin(), output.size()};
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_JSON_CONTROL, actual != "{}");
	::llc::SControlState restored = {};
	restored.Parent = 7;
	restored.Flag = ::llc::GUI_CONTROL_FLAG_Selected;
	::llc::SJSONReader readerDefault = {};
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_JSON_CONTROL, 0 > ::llc::jsonParse(readerDefault, actual, ::llc::JSON_PARSE_STRICT));
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_JSON_CONTROL, 0 > ::llc::json(restored, readerDefault));
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_JSON_CONTROL, restored.Parent != state.Parent || restored.Flag != state.Flag || restored.Mask != state.Mask);
	output.clear();
	state.Parent = 3;
	state.Flag = (::llc::GUI_CONTROL_FLAG)(::llc::GUI_CONTROL_FLAG_Hidden | ::llc::GUI_CONTROL_FLAG_Dragging);
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_JSON_CONTROL, 0 > ::llc::json(state, output));
	actual = {output.begin(), output.size()};
	LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_JSON_CONTROL, actual != "{\"Parent\":3,\"Flag\":[\"HIDDEN\",\"DRAGGING\"]}", "Actual:%.*s", LLC_VIEW_ARGS(actual));
	output.clear();
	state.Mask = ::llc::bit_clear(::llc::GUI_CONTROL_FLAG_All, ::llc::GUI_CONTROL_FLAG_Hidden);
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_JSON_CONTROL, 0 > ::llc::json(state, output));
	actual = {output.begin(), output.size()};
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_JSON_CONTROL, actual != "{\"Parent\":3,\"Flag\":[\"HIDDEN\",\"DRAGGING\"],\"Mask\":65534}");
	::llc::SJSONReader readerChanged = {};
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_JSON_CONTROL, 0 > ::llc::jsonParse(readerChanged, actual, ::llc::JSON_PARSE_STRICT));
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_JSON_CONTROL, 0 > ::llc::json(restored, readerChanged));
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_JSON_CONTROL, restored.Parent != state.Parent || restored.Flag != state.Flag || restored.Mask != state.Mask);
	::llc::asc_t roundTrip;
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_JSON_CONTROL, 0 > ::llc::json(restored, roundTrip));
	::llc::vcst_t roundTripText = {roundTrip.begin(), roundTrip.size()};
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_JSON_CONTROL, roundTripText != actual);
	#define LLC_TEST_GUI_JSON_ROUNDTRIP(TYPE, CHANGE) { \
		::llc::TYPE source = {}; CHANGE; \
		::llc::asc_t encoded = {}; \
		LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_JSON_CONTROL, 0 > ::llc::json(source, encoded)); \
		::llc::vcst_t encodedView = {encoded.begin(), encoded.size()}; \
		::llc::SJSONReader parsed = {}; \
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_JSON_CONTROL, 0 > ::llc::jsonParse(parsed, encodedView, ::llc::JSON_PARSE_STRICT), "Type:%s JSON:%.*s", #TYPE, LLC_VIEW_ARGS(encodedView)); \
		::llc::TYPE decoded = {}; \
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_JSON_CONTROL, 0 > ::llc::json(decoded, parsed), "Type:%s JSON:%.*s", #TYPE, LLC_VIEW_ARGS(encodedView)); \
		::llc::asc_t reproduced = {}; \
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_JSON_CONTROL, 0 > ::llc::json(decoded, reproduced), "Type:%s", #TYPE); \
		::llc::vcst_t reproducedView = {reproduced.begin(), reproduced.size()}; \
		LLC_TEST_REQUIREF(errors, GUI_TEST_RESULT_JSON_CONTROL, encodedView != reproducedView, "Type:%s JSON:%.*s", #TYPE, LLC_VIEW_ARGS(encodedView)); \
	}
	LLC_TEST_GUI_JSON_ROUNDTRIP(SControlPlacement, { source.Area.Offset.x = 17; source.RelativeBorderSize = ::llc::GUI_CONTROL_LIMIT_Outer; });
	LLC_TEST_GUI_JSON_ROUNDTRIP(SControlDraw, { source.ColorTheme = 4; source.UseNewPalettes = true; source.Palettes[3] = 8; });
	LLC_TEST_GUI_JSON_ROUNDTRIP(SControlRectangle, source.Local.Size.x = 24);
	LLC_TEST_GUI_JSON_ROUNDTRIP(SControlArea, source.Rectangles[2].Offset.y = 13);
	LLC_TEST_GUI_JSON_ROUNDTRIP(SControlRectangleGPU, source.Global.Size.x = 2.5f);
	LLC_TEST_GUI_JSON_ROUNDTRIP(SControlAreaGPU, source.Triangles[3].B.y = 3.5f);
	LLC_TEST_GUI_JSON_ROUNDTRIP(SControlAttachId, { source.IdControl = 9; source.Total = -1; });
	LLC_TEST_GUI_JSON_ROUNDTRIP(SControlConstraints, { source.DockToControl.Right = 4; source.AttachSizeToText.x = true; });
	LLC_TEST_GUI_JSON_ROUNDTRIP(SControlText, source.Text = "borrowed text");
	LLC_TEST_GUI_JSON_ROUNDTRIP(SControlTheme, source.ColorCombos[2][3] = 6);
	LLC_TEST_GUI_JSON_ROUNDTRIP(SControlImage, { source.ImageOffset.x = 7; source.ImageInvertX = 1; ::llc::n2u2_t imageSize = {}; imageSize.x = 2; imageSize.y = 3; if_fail_fe(source.Temp.resize(imageSize)); source.Image = source.Temp.Color.View; });
	#undef LLC_TEST_GUI_JSON_ROUNDTRIP
	::llc::asc_t textJSON = {};
	::llc::SControlText sourceText = {}, loadedText = {};
	sourceText.Text = "borrowed text";
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_JSON_CONTROL, 0 > ::llc::json(sourceText, textJSON));
	::llc::vcst_t textJSONView = {textJSON.begin(), textJSON.size()};
	::llc::SJSONReader textReader = {};
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_JSON_CONTROL, 0 > ::llc::jsonParse(textReader, textJSONView, ::llc::JSON_PARSE_STRICT));
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_JSON_CONTROL, 0 > ::llc::json(loadedText, textReader));
	cnst ::llc::err_t textNode = ::llc::jsonObjectValueGet(textReader, 0, "Text");
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_JSON_CONTROL, textNode < 0);
	LLC_TEST_REQUIRE(errors, GUI_TEST_RESULT_JSON_CONTROL, loadedText.Text.begin() != textReader.Reader.View[textNode].begin());
	rtrn 0;
}

::llc::err_t test_gui(::llc::ATestError & errors, [[maybe_unused]] ::llc::vcst_t outputFolder) {
	if_fail_fe(::testGUIControlJSON(errors));
	if_fail_fe(::testGUIVisualScene(errors, outputFolder));
	if_fail_fe(::testGUIUpdateDrawOrder(errors));
	if_fail_fe(::testGUITextCore(errors));
	if_fail_fe(::testGUIControlStateQueries(errors));
	if_fail_fe(::testGUIControlStateMutations(errors));
	if_fail_fe(::testGUIControlStateEvents(errors));
	if_fail_fe(::testGUIControlLifecycle(errors));
	if_fail_fe(::testGUIMetricAlignment(errors));
	if_fail_fe(::testGUIMetricAreas(errors));
	if_fail_fe(::testGUIMetricHierarchy(errors));
	if_fail_fe(::testGUIMetricConstraints(errors));
	if_fail_fe(::testGUIHitTesting(errors));
	if_fail_fe(::testGUIAutomaticFront(errors));
	if_fail_fe(::testGUIInputSequence(errors));
	if_fail_fe(::testGUILayoutAndInput(errors));
	if_fail_fe(::testGUIDrawCore(errors, outputFolder));
	if_fail_fe(::testGUIDrawText(errors));
	if_fail_fe(::testGUIDrawImage(errors));
	if_fail_fe(::testGUIDraw(errors));
	if_fail_fe(::testGUIVirtualKeyboard(errors));
	if_fail_fe(::testGUIViewportOperations(errors));
	if_fail_fe(::testGUIHierarchyClipping(errors));
	rtrn ::testGUIComponents(errors);
}
