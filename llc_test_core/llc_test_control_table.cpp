#include "llc_gui.h"
#include "llc_test_core.h"

GDEFINE_ENUM_TYPE(CONTROL_TABLE_TEST_RESULT, ::llc::u0_t);
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, EMPTY              ,  0, "A new control table must have no indexed or queued state.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, CREATE_INDEX       ,  1, "Sequential control creation must return the matching table index.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, PARALLEL_COUNT     ,  2, "Control creation must keep every indexed table array synchronized.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, STATE_DEFAULT      ,  3, "A created control must initialize state and parent identity.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, TEXT_STATE_DEFAULT ,  4, "A created control must initialize empty per-character state.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, PLACEMENT_DEFAULT  ,  5, "A created control must initialize placement defaults.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, AREA_DEFAULT       ,  6, "A created control must initialize empty calculated areas.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, CONSTRAINT_DEFAULT ,  7, "A created control must initialize constraint defaults.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, DRAW_DEFAULT       ,  8, "A created control must initialize drawing state and the supplied palettes.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, TEXT_DEFAULT       ,  9, "A created control must initialize text defaults.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, IMAGE_DEFAULT      , 10, "A created control must initialize empty image state.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, CHILDREN_DEFAULT   , 11, "A created control must initialize an empty child list.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, REUSE_INDEX        , 12, "Control creation must reuse an unused slot before growing the table.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, REUSE_COUNT        , 13, "Reusing a control slot must preserve every indexed table count.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, REUSE_STATE        , 14, "A reused control slot must reset stale state and parent identity.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, REUSE_TEXT_STATE   , 15, "A reused control slot must discard stale per-character state.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, REUSE_PLACEMENT    , 16, "A reused control slot must reset stale placement.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, REUSE_AREA         , 17, "A reused control slot must reset stale calculated areas.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, REUSE_CONSTRAINT   , 18, "A reused control slot must reset stale constraints.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, REUSE_DRAW         , 19, "A reused control slot must reset stale drawing state and apply the supplied palettes.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, REUSE_TEXT         , 20, "A reused control slot must reset stale text.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, REUSE_IMAGE        , 21, "A reused control slot must reset stale image state.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, REUSE_CHILDREN     , 22, "A reused control slot must discard stale children.");

struct SControlInstance {
	::llc::SControlState					State		= {};
	::llc::apod<::llc::STextState>		TextState	= {};
	::llc::SControlPlacement			Placement	= {};
	::llc::SControlArea					Area		= {};
	::llc::SControlConstraints			Constraints	= {};
	::llc::SControlDraw					Draw		= {};
	::llc::SControlText					Text		= {};
	::llc::SControlImage					Image		= {};
	::llc::acid							Children	= {};
};

sttc ::llc::err_t testControlStateDefaults		(::llc::ATestError & errors, cnst SControlInstance & instance, cnst SControlInstance & defaults, ::llc::cid_t index);
sttc ::llc::err_t testControlPlacementDefaults	(::llc::ATestError & errors, cnst SControlInstance & instance, cnst SControlInstance & defaults);
sttc ::llc::err_t testControlAreaDefaults		(::llc::ATestError & errors, cnst SControlInstance & instance, cnst SControlInstance & defaults);
sttc ::llc::err_t testControlConstraintDefaults	(::llc::ATestError & errors, cnst SControlInstance & instance, cnst SControlInstance & defaults);
sttc ::llc::err_t testControlDrawDefaults		(::llc::ATestError & errors, cnst SControlInstance & instance, cnst SControlInstance & defaults);
sttc ::llc::err_t testControlTextDefaults		(::llc::ATestError & errors, cnst SControlInstance & instance, cnst SControlInstance & defaults);
sttc ::llc::err_t testControlImageDefaults		(::llc::ATestError & errors, cnst SControlInstance & instance, cnst SControlInstance & defaults);
sttc ::llc::err_t testControlChildrenDefaults	(::llc::ATestError & errors, cnst SControlInstance & instance, cnst SControlInstance & defaults, ::llc::cid_t index);
sttc ::llc::err_t testControlReuseCounts		(::llc::ATestError & errors, cnst ::llc::SControlTable & controls, ::llc::u2_t count);
sttc ::llc::err_t testControlReuseDefaults		(::llc::ATestError & errors, cnst SControlInstance & reused, cnst SControlInstance & defaults, ::llc::cid_t index);

sttc ::llc::err_t testControlTableEmpty(::llc::ATestError & errors) {
	::llc::SControlTable controls = {};
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_EMPTY, controls.States.size()     , "States count:%u, expected:0."     , controls.States.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_EMPTY, controls.TextState.size()  , "TextState count:%u, expected:0."  , controls.TextState.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_EMPTY, controls.Placement.size()  , "Placement count:%u, expected:0."  , controls.Placement.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_EMPTY, controls.Area.size()       , "Area count:%u, expected:0."       , controls.Area.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_EMPTY, controls.Constraints.size(), "Constraints count:%u, expected:0.", controls.Constraints.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_EMPTY, controls.Draw.size()       , "Draw count:%u, expected:0."       , controls.Draw.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_EMPTY, controls.Text.size()       , "Text count:%u, expected:0."       , controls.Text.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_EMPTY, controls.Images.size()     , "Images count:%u, expected:0."     , controls.Images.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_EMPTY, controls.Children.size()   , "Children count:%u, expected:0."   , controls.Children.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_EMPTY, controls.EventQueue.size() , "EventQueue count:%u, expected:0." , controls.EventQueue.size());
	rtrn 0;
}

sttc ::llc::err_t testControlDefaults(::llc::ATestError & errors) {
	::llc::SControlTable controls = {};
	::llc::asts1_t<::llc::GUI_CONTROL_PALETTE_COUNT> defaultColors = {9, 8, 7, 6, 5, 4, 3, 2, 1, 0};
	cnst ::llc::cid_t first = ::llc::controlCreate(controls, defaultColors);
	LLC_TEST_REQUIREF(errors, CONTROL_TABLE_TEST_RESULT_CREATE_INDEX, first != 0, "First index:%i expected:0.", first);

	SControlInstance defaults = {};
	defaults.Draw.Palettes = defaultColors;

	cnst SControlInstance instance =
		{ controls.States[first], controls.TextState[first], controls.Placement[first], controls.Area[first], controls.Constraints[first]
		, controls.Draw[first], controls.Text[first], controls.Images[first], controls.Children[first]
		};
	if_fail_fe(::testControlStateDefaults(errors, instance, defaults, first));
	if_fail_fe(::testControlPlacementDefaults(errors, instance, defaults));
	if_fail_fe(::testControlAreaDefaults(errors, instance, defaults));
	if_fail_fe(::testControlConstraintDefaults(errors, instance, defaults));
	if_fail_fe(::testControlDrawDefaults(errors, instance, defaults));
	if_fail_fe(::testControlTextDefaults(errors, instance, defaults));
	if_fail_fe(::testControlImageDefaults(errors, instance, defaults));
	rtrn ::testControlChildrenDefaults(errors, instance, defaults, first);
}

sttc ::llc::err_t testControlStateDefaults(::llc::ATestError & errors, cnst SControlInstance & instance, cnst SControlInstance & defaults, ::llc::cid_t index) {
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_STATE_DEFAULT, instance.State.Parent != defaults.State.Parent, "State.Parent:%i, expected:%i.", instance.State.Parent, defaults.State.Parent);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_STATE_DEFAULT, instance.State.Flag != defaults.State.Flag, "State.Flag:%u, expected:%u.", (::llc::u2_t)instance.State.Flag, (::llc::u2_t)defaults.State.Flag);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_STATE_DEFAULT, instance.State.Mask != defaults.State.Mask, "State.Mask:%u, expected:%u.", (::llc::u2_t)instance.State.Mask, (::llc::u2_t)defaults.State.Mask);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_TEXT_STATE_DEFAULT, instance.TextState.size() != defaults.TextState.size(), "TextState[%i] count:%u, expected:%u.", index, instance.TextState.size(), defaults.TextState.size());
	rtrn 0;
}

sttc ::llc::err_t testControlPlacementDefaults(::llc::ATestError & errors, cnst SControlInstance & instance, cnst SControlInstance & defaults) {
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PLACEMENT_DEFAULT, instance.Placement.Area != defaults.Placement.Area
		, "Placement.Area offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, instance.Placement.Area.Offset.x, instance.Placement.Area.Offset.y, instance.Placement.Area.Size.x, instance.Placement.Area.Size.y
		, defaults.Placement.Area.Offset.x, defaults.Placement.Area.Offset.y, defaults.Placement.Area.Size.x, defaults.Placement.Area.Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PLACEMENT_DEFAULT, instance.Placement.Margin != defaults.Placement.Margin
		, "Placement.Margin:{%i,%i,%i,%i}, expected:{%i,%i,%i,%i}."
		, instance.Placement.Margin.Left, instance.Placement.Margin.Top, instance.Placement.Margin.Right, instance.Placement.Margin.Bottom
		, defaults.Placement.Margin.Left, defaults.Placement.Margin.Top, defaults.Placement.Margin.Right, defaults.Placement.Margin.Bottom);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PLACEMENT_DEFAULT, instance.Placement.Border != defaults.Placement.Border
		, "Placement.Border:{%i,%i,%i,%i}, expected:{%i,%i,%i,%i}."
		, instance.Placement.Border.Left, instance.Placement.Border.Top, instance.Placement.Border.Right, instance.Placement.Border.Bottom
		, defaults.Placement.Border.Left, defaults.Placement.Border.Top, defaults.Placement.Border.Right, defaults.Placement.Border.Bottom);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PLACEMENT_DEFAULT, instance.Placement.Align != defaults.Placement.Align, "Placement.Align:%i, expected:%i.", (int)instance.Placement.Align, (int)defaults.Placement.Align);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PLACEMENT_DEFAULT, instance.Placement.RelativeBorderSize != defaults.Placement.RelativeBorderSize, "Placement.RelativeBorderSize:%u, expected:%u.", (::llc::u2_t)instance.Placement.RelativeBorderSize, (::llc::u2_t)defaults.Placement.RelativeBorderSize);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PLACEMENT_DEFAULT, instance.Placement.RelativeMarginSize != defaults.Placement.RelativeMarginSize, "Placement.RelativeMarginSize:%u, expected:%u.", (::llc::u2_t)instance.Placement.RelativeMarginSize, (::llc::u2_t)defaults.Placement.RelativeMarginSize);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PLACEMENT_DEFAULT, instance.Placement.RelativeMetrics != defaults.Placement.RelativeMetrics, "Placement.RelativeMetrics:%u, expected:%u.", (::llc::u2_t)instance.Placement.RelativeMetrics, (::llc::u2_t)defaults.Placement.RelativeMetrics);
	rtrn 0;
}

sttc ::llc::err_t testControlAreaDefaults(::llc::ATestError & errors, cnst SControlInstance & instance, cnst SControlInstance & defaults) {
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, instance.Area.Total.Local != defaults.Area.Total.Local
		, "Area.Total.Local offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, instance.Area.Total.Local.Offset.x, instance.Area.Total.Local.Offset.y, instance.Area.Total.Local.Size.x, instance.Area.Total.Local.Size.y
		, defaults.Area.Total.Local.Offset.x, defaults.Area.Total.Local.Offset.y, defaults.Area.Total.Local.Size.x, defaults.Area.Total.Local.Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, instance.Area.Total.Global != defaults.Area.Total.Global
		, "Area.Total.Global offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, instance.Area.Total.Global.Offset.x, instance.Area.Total.Global.Offset.y, instance.Area.Total.Global.Size.x, instance.Area.Total.Global.Size.y
		, defaults.Area.Total.Global.Offset.x, defaults.Area.Total.Global.Offset.y, defaults.Area.Total.Global.Size.x, defaults.Area.Total.Global.Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, instance.Area.Client.Local != defaults.Area.Client.Local
		, "Area.Client.Local offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, instance.Area.Client.Local.Offset.x, instance.Area.Client.Local.Offset.y, instance.Area.Client.Local.Size.x, instance.Area.Client.Local.Size.y
		, defaults.Area.Client.Local.Offset.x, defaults.Area.Client.Local.Offset.y, defaults.Area.Client.Local.Size.x, defaults.Area.Client.Local.Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, instance.Area.Client.Global != defaults.Area.Client.Global
		, "Area.Client.Global offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, instance.Area.Client.Global.Offset.x, instance.Area.Client.Global.Offset.y, instance.Area.Client.Global.Size.x, instance.Area.Client.Global.Size.y
		, defaults.Area.Client.Global.Offset.x, defaults.Area.Client.Global.Offset.y, defaults.Area.Client.Global.Size.x, defaults.Area.Client.Global.Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, instance.Area.Text != defaults.Area.Text
		, "Area.Text offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, instance.Area.Text.Offset.x, instance.Area.Text.Offset.y, instance.Area.Text.Size.x, instance.Area.Text.Size.y
		, defaults.Area.Text.Offset.x, defaults.Area.Text.Offset.y, defaults.Area.Text.Size.x, defaults.Area.Text.Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, instance.Area.Rectangles[0] != defaults.Area.Rectangles[0]
		, "Area.Rectangles[0] offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, instance.Area.Rectangles[0].Offset.x, instance.Area.Rectangles[0].Offset.y, instance.Area.Rectangles[0].Size.x, instance.Area.Rectangles[0].Size.y
		, defaults.Area.Rectangles[0].Offset.x, defaults.Area.Rectangles[0].Offset.y, defaults.Area.Rectangles[0].Size.x, defaults.Area.Rectangles[0].Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, instance.Area.Rectangles[1] != defaults.Area.Rectangles[1]
		, "Area.Rectangles[1] offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, instance.Area.Rectangles[1].Offset.x, instance.Area.Rectangles[1].Offset.y, instance.Area.Rectangles[1].Size.x, instance.Area.Rectangles[1].Size.y
		, defaults.Area.Rectangles[1].Offset.x, defaults.Area.Rectangles[1].Offset.y, defaults.Area.Rectangles[1].Size.x, defaults.Area.Rectangles[1].Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, instance.Area.Rectangles[2] != defaults.Area.Rectangles[2]
		, "Area.Rectangles[2] offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, instance.Area.Rectangles[2].Offset.x, instance.Area.Rectangles[2].Offset.y, instance.Area.Rectangles[2].Size.x, instance.Area.Rectangles[2].Size.y
		, defaults.Area.Rectangles[2].Offset.x, defaults.Area.Rectangles[2].Offset.y, defaults.Area.Rectangles[2].Size.x, defaults.Area.Rectangles[2].Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, instance.Area.Rectangles[3] != defaults.Area.Rectangles[3]
		, "Area.Rectangles[3] offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, instance.Area.Rectangles[3].Offset.x, instance.Area.Rectangles[3].Offset.y, instance.Area.Rectangles[3].Size.x, instance.Area.Rectangles[3].Size.y
		, defaults.Area.Rectangles[3].Offset.x, defaults.Area.Rectangles[3].Offset.y, defaults.Area.Rectangles[3].Size.x, defaults.Area.Rectangles[3].Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, instance.Area.Rectangles[4] != defaults.Area.Rectangles[4]
		, "Area.Rectangles[4] offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, instance.Area.Rectangles[4].Offset.x, instance.Area.Rectangles[4].Offset.y, instance.Area.Rectangles[4].Size.x, instance.Area.Rectangles[4].Size.y
		, defaults.Area.Rectangles[4].Offset.x, defaults.Area.Rectangles[4].Offset.y, defaults.Area.Rectangles[4].Size.x, defaults.Area.Rectangles[4].Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, instance.Area.Triangles[0] != defaults.Area.Triangles[0], "Area.Triangles[0]:{{%i,%i},{%i,%i},{%i,%i}}, expected:{{%i,%i},{%i,%i},{%i,%i}}.", instance.Area.Triangles[0].A.x, instance.Area.Triangles[0].A.y, instance.Area.Triangles[0].B.x, instance.Area.Triangles[0].B.y, instance.Area.Triangles[0].C.x, instance.Area.Triangles[0].C.y, defaults.Area.Triangles[0].A.x, defaults.Area.Triangles[0].A.y, defaults.Area.Triangles[0].B.x, defaults.Area.Triangles[0].B.y, defaults.Area.Triangles[0].C.x, defaults.Area.Triangles[0].C.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, instance.Area.Triangles[1] != defaults.Area.Triangles[1], "Area.Triangles[1]:{{%i,%i},{%i,%i},{%i,%i}}, expected:{{%i,%i},{%i,%i},{%i,%i}}.", instance.Area.Triangles[1].A.x, instance.Area.Triangles[1].A.y, instance.Area.Triangles[1].B.x, instance.Area.Triangles[1].B.y, instance.Area.Triangles[1].C.x, instance.Area.Triangles[1].C.y, defaults.Area.Triangles[1].A.x, defaults.Area.Triangles[1].A.y, defaults.Area.Triangles[1].B.x, defaults.Area.Triangles[1].B.y, defaults.Area.Triangles[1].C.x, defaults.Area.Triangles[1].C.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, instance.Area.Triangles[2] != defaults.Area.Triangles[2], "Area.Triangles[2]:{{%i,%i},{%i,%i},{%i,%i}}, expected:{{%i,%i},{%i,%i},{%i,%i}}.", instance.Area.Triangles[2].A.x, instance.Area.Triangles[2].A.y, instance.Area.Triangles[2].B.x, instance.Area.Triangles[2].B.y, instance.Area.Triangles[2].C.x, instance.Area.Triangles[2].C.y, defaults.Area.Triangles[2].A.x, defaults.Area.Triangles[2].A.y, defaults.Area.Triangles[2].B.x, defaults.Area.Triangles[2].B.y, defaults.Area.Triangles[2].C.x, defaults.Area.Triangles[2].C.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, instance.Area.Triangles[3] != defaults.Area.Triangles[3], "Area.Triangles[3]:{{%i,%i},{%i,%i},{%i,%i}}, expected:{{%i,%i},{%i,%i},{%i,%i}}.", instance.Area.Triangles[3].A.x, instance.Area.Triangles[3].A.y, instance.Area.Triangles[3].B.x, instance.Area.Triangles[3].B.y, instance.Area.Triangles[3].C.x, instance.Area.Triangles[3].C.y, defaults.Area.Triangles[3].A.x, defaults.Area.Triangles[3].A.y, defaults.Area.Triangles[3].B.x, defaults.Area.Triangles[3].B.y, defaults.Area.Triangles[3].C.x, defaults.Area.Triangles[3].C.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, instance.Area.Triangles[4] != defaults.Area.Triangles[4], "Area.Triangles[4]:{{%i,%i},{%i,%i},{%i,%i}}, expected:{{%i,%i},{%i,%i},{%i,%i}}.", instance.Area.Triangles[4].A.x, instance.Area.Triangles[4].A.y, instance.Area.Triangles[4].B.x, instance.Area.Triangles[4].B.y, instance.Area.Triangles[4].C.x, instance.Area.Triangles[4].C.y, defaults.Area.Triangles[4].A.x, defaults.Area.Triangles[4].A.y, defaults.Area.Triangles[4].B.x, defaults.Area.Triangles[4].B.y, defaults.Area.Triangles[4].C.x, defaults.Area.Triangles[4].C.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, instance.Area.Triangles[5] != defaults.Area.Triangles[5], "Area.Triangles[5]:{{%i,%i},{%i,%i},{%i,%i}}, expected:{{%i,%i},{%i,%i},{%i,%i}}.", instance.Area.Triangles[5].A.x, instance.Area.Triangles[5].A.y, instance.Area.Triangles[5].B.x, instance.Area.Triangles[5].B.y, instance.Area.Triangles[5].C.x, instance.Area.Triangles[5].C.y, defaults.Area.Triangles[5].A.x, defaults.Area.Triangles[5].A.y, defaults.Area.Triangles[5].B.x, defaults.Area.Triangles[5].B.y, defaults.Area.Triangles[5].C.x, defaults.Area.Triangles[5].C.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, instance.Area.Triangles[6] != defaults.Area.Triangles[6], "Area.Triangles[6]:{{%i,%i},{%i,%i},{%i,%i}}, expected:{{%i,%i},{%i,%i},{%i,%i}}.", instance.Area.Triangles[6].A.x, instance.Area.Triangles[6].A.y, instance.Area.Triangles[6].B.x, instance.Area.Triangles[6].B.y, instance.Area.Triangles[6].C.x, instance.Area.Triangles[6].C.y, defaults.Area.Triangles[6].A.x, defaults.Area.Triangles[6].A.y, defaults.Area.Triangles[6].B.x, defaults.Area.Triangles[6].B.y, defaults.Area.Triangles[6].C.x, defaults.Area.Triangles[6].C.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, instance.Area.Triangles[7] != defaults.Area.Triangles[7], "Area.Triangles[7]:{{%i,%i},{%i,%i},{%i,%i}}, expected:{{%i,%i},{%i,%i},{%i,%i}}.", instance.Area.Triangles[7].A.x, instance.Area.Triangles[7].A.y, instance.Area.Triangles[7].B.x, instance.Area.Triangles[7].B.y, instance.Area.Triangles[7].C.x, instance.Area.Triangles[7].C.y, defaults.Area.Triangles[7].A.x, defaults.Area.Triangles[7].A.y, defaults.Area.Triangles[7].B.x, defaults.Area.Triangles[7].B.y, defaults.Area.Triangles[7].C.x, defaults.Area.Triangles[7].C.y);
	rtrn 0;
}

sttc ::llc::err_t testControlConstraintDefaults(::llc::ATestError & errors, cnst SControlInstance & instance, cnst SControlInstance & defaults) {
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_CONSTRAINT_DEFAULT, instance.Constraints.AttachSizeToControl != defaults.Constraints.AttachSizeToControl, "Constraints.AttachSizeToControl:{%i,%i}, expected:{%i,%i}.", instance.Constraints.AttachSizeToControl.x, instance.Constraints.AttachSizeToControl.y, defaults.Constraints.AttachSizeToControl.x, defaults.Constraints.AttachSizeToControl.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_CONSTRAINT_DEFAULT, instance.Constraints.AttachSizeToText != defaults.Constraints.AttachSizeToText, "Constraints.AttachSizeToText:{%u,%u}, expected:{%u,%u}.", (::llc::u2_t)instance.Constraints.AttachSizeToText.x, (::llc::u2_t)instance.Constraints.AttachSizeToText.y, (::llc::u2_t)defaults.Constraints.AttachSizeToText.x, (::llc::u2_t)defaults.Constraints.AttachSizeToText.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_CONSTRAINT_DEFAULT, instance.Constraints.DockToControl != defaults.Constraints.DockToControl, "Constraints.DockToControl:{%i,%i,%i,%i}, expected:{%i,%i,%i,%i}.", instance.Constraints.DockToControl.Left, instance.Constraints.DockToControl.Top, instance.Constraints.DockToControl.Right, instance.Constraints.DockToControl.Bottom, defaults.Constraints.DockToControl.Left, defaults.Constraints.DockToControl.Top, defaults.Constraints.DockToControl.Right, defaults.Constraints.DockToControl.Bottom);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_CONSTRAINT_DEFAULT, instance.Constraints.SizeMinMax != defaults.Constraints.SizeMinMax, "Constraints.SizeMinMax min:{%i,%i} max:{%i,%i}, expected min:{%i,%i} max:{%i,%i}.", instance.Constraints.SizeMinMax.Min.x, instance.Constraints.SizeMinMax.Min.y, instance.Constraints.SizeMinMax.Max.x, instance.Constraints.SizeMinMax.Max.y, defaults.Constraints.SizeMinMax.Min.x, defaults.Constraints.SizeMinMax.Min.y, defaults.Constraints.SizeMinMax.Max.x, defaults.Constraints.SizeMinMax.Max.y);
	rtrn 0;
}

sttc ::llc::err_t testControlDrawDefaults(::llc::ATestError & errors, cnst SControlInstance & instance, cnst SControlInstance & defaults) {
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, instance.Draw.ColorMode != defaults.Draw.ColorMode, "Draw.ColorMode:%u, expected:%u.", (::llc::u2_t)instance.Draw.ColorMode, (::llc::u2_t)defaults.Draw.ColorMode);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, instance.Draw.FrameOut != defaults.Draw.FrameOut, "Draw.FrameOut:%u, expected:%u.", (::llc::u2_t)instance.Draw.FrameOut, (::llc::u2_t)defaults.Draw.FrameOut);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, instance.Draw.NoBorder != defaults.Draw.NoBorder, "Draw.NoBorder:%u, expected:%u.", (::llc::u2_t)instance.Draw.NoBorder, (::llc::u2_t)defaults.Draw.NoBorder);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, instance.Draw.NoClient != defaults.Draw.NoClient, "Draw.NoClient:%u, expected:%u.", (::llc::u2_t)instance.Draw.NoClient, (::llc::u2_t)defaults.Draw.NoClient);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, instance.Draw.UseNewPalettes != defaults.Draw.UseNewPalettes, "Draw.UseNewPalettes:%u, expected:%u.", (::llc::u2_t)instance.Draw.UseNewPalettes, (::llc::u2_t)defaults.Draw.UseNewPalettes);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, instance.Draw.ColorTheme != defaults.Draw.ColorTheme, "Draw.ColorTheme:%i, expected:%i.", instance.Draw.ColorTheme, defaults.Draw.ColorTheme);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, instance.Draw.Palettes[0] != defaults.Draw.Palettes[0], "Draw.Palettes[0]:%i, expected:%i.", instance.Draw.Palettes[0], defaults.Draw.Palettes[0]);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, instance.Draw.Palettes[1] != defaults.Draw.Palettes[1], "Draw.Palettes[1]:%i, expected:%i.", instance.Draw.Palettes[1], defaults.Draw.Palettes[1]);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, instance.Draw.Palettes[2] != defaults.Draw.Palettes[2], "Draw.Palettes[2]:%i, expected:%i.", instance.Draw.Palettes[2], defaults.Draw.Palettes[2]);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, instance.Draw.Palettes[3] != defaults.Draw.Palettes[3], "Draw.Palettes[3]:%i, expected:%i.", instance.Draw.Palettes[3], defaults.Draw.Palettes[3]);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, instance.Draw.Palettes[4] != defaults.Draw.Palettes[4], "Draw.Palettes[4]:%i, expected:%i.", instance.Draw.Palettes[4], defaults.Draw.Palettes[4]);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, instance.Draw.Palettes[5] != defaults.Draw.Palettes[5], "Draw.Palettes[5]:%i, expected:%i.", instance.Draw.Palettes[5], defaults.Draw.Palettes[5]);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, instance.Draw.Palettes[6] != defaults.Draw.Palettes[6], "Draw.Palettes[6]:%i, expected:%i.", instance.Draw.Palettes[6], defaults.Draw.Palettes[6]);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, instance.Draw.Palettes[7] != defaults.Draw.Palettes[7], "Draw.Palettes[7]:%i, expected:%i.", instance.Draw.Palettes[7], defaults.Draw.Palettes[7]);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, instance.Draw.Palettes[8] != defaults.Draw.Palettes[8], "Draw.Palettes[8]:%i, expected:%i.", instance.Draw.Palettes[8], defaults.Draw.Palettes[8]);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, instance.Draw.Palettes[9] != defaults.Draw.Palettes[9], "Draw.Palettes[9]:%i, expected:%i.", instance.Draw.Palettes[9], defaults.Draw.Palettes[9]);
	rtrn 0;
}

sttc ::llc::err_t testControlTextDefaults(::llc::ATestError & errors, cnst SControlInstance & instance, cnst SControlInstance & defaults) {
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_TEXT_DEFAULT, instance.Text.Text.size() != defaults.Text.Text.size(), "Text.Text length:%u, expected:%u.", instance.Text.Text.size(), defaults.Text.Text.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_TEXT_DEFAULT, instance.Text.Align != defaults.Text.Align, "Text.Align:%i, expected:%i.", (int)instance.Text.Align, (int)defaults.Text.Align);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_TEXT_DEFAULT, instance.Text.FontSelected != defaults.Text.FontSelected, "Text.FontSelected:%i, expected:%i.", instance.Text.FontSelected, defaults.Text.FontSelected);
	rtrn 0;
}

sttc ::llc::err_t testControlImageDefaults(::llc::ATestError & errors, cnst SControlInstance & instance, cnst SControlInstance & defaults) {
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_IMAGE_DEFAULT, instance.Image.Temp.metrics() != defaults.Image.Temp.metrics(), "Images.Temp metrics:{%u,%u}, expected:{%u,%u}.", instance.Image.Temp.metrics().x, instance.Image.Temp.metrics().y, defaults.Image.Temp.metrics().x, defaults.Image.Temp.metrics().y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_IMAGE_DEFAULT, instance.Image.Temp.size() != defaults.Image.Temp.size(), "Images.Temp cell count:%u, expected:%u.", instance.Image.Temp.size(), defaults.Image.Temp.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_IMAGE_DEFAULT, instance.Image.Image.metrics() != defaults.Image.Image.metrics(), "Images.Image metrics:{%u,%u}, expected:{%u,%u}.", instance.Image.Image.metrics().x, instance.Image.Image.metrics().y, defaults.Image.Image.metrics().x, defaults.Image.Image.metrics().y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_IMAGE_DEFAULT, instance.Image.Image.size() != defaults.Image.Image.size(), "Images.Image cell count:%u, expected:%u.", instance.Image.Image.size(), defaults.Image.Image.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_IMAGE_DEFAULT, instance.Image.ImageOffset != defaults.Image.ImageOffset, "Images.ImageOffset:{%i,%i}, expected:{%i,%i}.", instance.Image.ImageOffset.x, instance.Image.ImageOffset.y, defaults.Image.ImageOffset.x, defaults.Image.ImageOffset.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_IMAGE_DEFAULT, instance.Image.ImageAlign != defaults.Image.ImageAlign, "Images.ImageAlign:%u, expected:%u.", (::llc::u2_t)instance.Image.ImageAlign, (::llc::u2_t)defaults.Image.ImageAlign);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_IMAGE_DEFAULT, instance.Image.ImageInvertX != defaults.Image.ImageInvertX, "Images.ImageInvertX:%u, expected:%u.", (::llc::u2_t)instance.Image.ImageInvertX, (::llc::u2_t)defaults.Image.ImageInvertX);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_IMAGE_DEFAULT, instance.Image.ImageInvertY != defaults.Image.ImageInvertY, "Images.ImageInvertY:%u, expected:%u.", (::llc::u2_t)instance.Image.ImageInvertY, (::llc::u2_t)defaults.Image.ImageInvertY);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_IMAGE_DEFAULT, instance.Image.Rotation != defaults.Image.Rotation, "Images.Rotation:%u, expected:%u.", (::llc::u2_t)instance.Image.Rotation, (::llc::u2_t)defaults.Image.Rotation);
	rtrn 0;
}

sttc ::llc::err_t testControlChildrenDefaults(::llc::ATestError & errors, cnst SControlInstance & instance, cnst SControlInstance & defaults, ::llc::cid_t index) {
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_CHILDREN_DEFAULT, instance.Children.size() != defaults.Children.size(), "Children[%i] count:%u, expected:%u.", index, instance.Children.size(), defaults.Children.size());
	rtrn 0;
}

sttc ::llc::err_t testControlTableGrowth(::llc::ATestError & errors) {
	::llc::SControlTable controls = {};
	::llc::asts1_t<::llc::GUI_CONTROL_PALETTE_COUNT> defaultColors = {9, 8, 7, 6, 5, 4, 3, 2, 1, 0};
	if_fail_fe(::llc::controlCreate(controls, defaultColors));
	cnst ::llc::cid_t second = ::llc::controlCreate(controls, defaultColors);
	cnst ::llc::cid_t third = ::llc::controlCreate(controls, defaultColors);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_CREATE_INDEX, second != 1, "Second index:%i, expected:1.", second);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_CREATE_INDEX, third != 2, "Third index:%i, expected:2.", third);
	cnst ::llc::u2_t count = controls.States.size();
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PARALLEL_COUNT, count != 3, "States count:%u, expected:3.", count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PARALLEL_COUNT, controls.TextState.size() != count, "TextState count:%u, expected:%u.", controls.TextState.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PARALLEL_COUNT, controls.Placement.size() != count, "Placement count:%u, expected:%u.", controls.Placement.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PARALLEL_COUNT, controls.Area.size() != count, "Area count:%u, expected:%u.", controls.Area.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PARALLEL_COUNT, controls.Constraints.size() != count, "Constraints count:%u, expected:%u.", controls.Constraints.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PARALLEL_COUNT, controls.Draw.size() != count, "Draw count:%u, expected:%u.", controls.Draw.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PARALLEL_COUNT, controls.Text.size() != count, "Text count:%u, expected:%u.", controls.Text.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PARALLEL_COUNT, controls.Images.size() != count, "Images count:%u, expected:%u.", controls.Images.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PARALLEL_COUNT, controls.Children.size() != count, "Children count:%u, expected:%u.", controls.Children.size(), count);
	rtrn 0;
}

sttc ::llc::err_t testControlSlotReuse(::llc::ATestError & errors) {
	::llc::SControlTable controls = {};
	::llc::asts1_t<::llc::GUI_CONTROL_PALETTE_COUNT> defaultColors = {9, 8, 7, 6, 5, 4, 3, 2, 1, 0};
	cnst ::llc::cid_t first = ::llc::controlCreate(controls, defaultColors);
	cnst ::llc::cid_t second = ::llc::controlCreate(controls, defaultColors);
	cnst ::llc::cid_t third = ::llc::controlCreate(controls, defaultColors);
	if_fail_fef(first, "First control index:%i.", first);
	if_fail_fef(second, "Second control index:%i.", second);
	if_fail_fef(third, "Third control index:%i.", third);
	cnst ::llc::u2_t count = controls.States.size();

	controls.States[third].Parent = second;
	controls.States[third].Flag = ::llc::GUI_CONTROL_FLAG_Selected;
	controls.States[third].Mask = ::llc::GUI_CONTROL_FLAG_Selected;
	if_fail_fe(controls.TextState[third].push_back(::llc::STextState{first}));
	controls.Placement[third].Area = {{7, 9}, {31, 27}};
	controls.Area[third].Total.Local = {{11, 13}, {37, 41}};
	controls.Constraints[third].AttachSizeToControl = {first, second};
	controls.Draw[third].FrameOut = true;
	controls.Draw[third].ColorTheme = 37;
	controls.Text[third].Text = "STALE";
	controls.Images[third].ImageOffset = {17, 19};
	controls.Images[third].ImageInvertX = true;
	if_fail_fe(controls.Children[third].push_back(first));
	controls.SetUnused(third, true);

	::llc::asts1_t<::llc::GUI_CONTROL_PALETTE_COUNT> reuseColors = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19};
	cnst ::llc::cid_t reusedIndex = ::llc::controlCreate(controls, reuseColors);
	LLC_TEST_REQUIREF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_INDEX, reusedIndex != third, "Reused index:%i, expected:%i.", reusedIndex, third);

	SControlInstance reuseDefaults = {};
	reuseDefaults.Draw.Palettes = reuseColors;
	cnst SControlInstance reused =
		{ controls.States[reusedIndex], controls.TextState[reusedIndex], controls.Placement[reusedIndex], controls.Area[reusedIndex], controls.Constraints[reusedIndex]
		, controls.Draw[reusedIndex], controls.Text[reusedIndex], controls.Images[reusedIndex], controls.Children[reusedIndex]
		};
	if_fail_fe(::testControlReuseCounts(errors, controls, count));
	rtrn ::testControlReuseDefaults(errors, reused, reuseDefaults, reusedIndex);
}

sttc ::llc::err_t testControlReuseCounts(::llc::ATestError & errors, cnst ::llc::SControlTable & controls, ::llc::u2_t count) {
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_COUNT, controls.States.size() != count, "States count:%u, expected:%u.", controls.States.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_COUNT, controls.TextState.size() != count, "TextState count:%u, expected:%u.", controls.TextState.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_COUNT, controls.Placement.size() != count, "Placement count:%u, expected:%u.", controls.Placement.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_COUNT, controls.Area.size() != count, "Area count:%u, expected:%u.", controls.Area.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_COUNT, controls.Constraints.size() != count, "Constraints count:%u, expected:%u.", controls.Constraints.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_COUNT, controls.Draw.size() != count, "Draw count:%u, expected:%u.", controls.Draw.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_COUNT, controls.Text.size() != count, "Text count:%u, expected:%u.", controls.Text.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_COUNT, controls.Images.size() != count, "Images count:%u, expected:%u.", controls.Images.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_COUNT, controls.Children.size() != count, "Children count:%u, expected:%u.", controls.Children.size(), count);
	rtrn 0;
}

sttc ::llc::err_t testControlReuseDefaults(::llc::ATestError & errors, cnst SControlInstance & reused, cnst SControlInstance & defaults, ::llc::cid_t index) {
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_STATE, reused.State.Parent != defaults.State.Parent, "Reused State.Parent:%i, expected:%i.", reused.State.Parent, defaults.State.Parent);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_STATE, reused.State.Flag != defaults.State.Flag, "Reused State.Flag:%u, expected:%u.", (::llc::u2_t)reused.State.Flag, (::llc::u2_t)defaults.State.Flag);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_STATE, reused.State.Mask != defaults.State.Mask, "Reused State.Mask:%u, expected:%u.", (::llc::u2_t)reused.State.Mask, (::llc::u2_t)defaults.State.Mask);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_TEXT_STATE, reused.TextState.size() != defaults.TextState.size(), "Reused TextState[%i] count:%u, expected:%u.", index, reused.TextState.size(), defaults.TextState.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_PLACEMENT, reused.Placement.Area != defaults.Placement.Area
		, "Reused Placement.Area offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, reused.Placement.Area.Offset.x, reused.Placement.Area.Offset.y, reused.Placement.Area.Size.x, reused.Placement.Area.Size.y
		, defaults.Placement.Area.Offset.x, defaults.Placement.Area.Offset.y, defaults.Placement.Area.Size.x, defaults.Placement.Area.Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_AREA, reused.Area.Total.Local != defaults.Area.Total.Local
		, "Reused Area.Total.Local offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, reused.Area.Total.Local.Offset.x, reused.Area.Total.Local.Offset.y, reused.Area.Total.Local.Size.x, reused.Area.Total.Local.Size.y
		, defaults.Area.Total.Local.Offset.x, defaults.Area.Total.Local.Offset.y, defaults.Area.Total.Local.Size.x, defaults.Area.Total.Local.Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_CONSTRAINT, reused.Constraints.AttachSizeToControl != defaults.Constraints.AttachSizeToControl
		, "Reused Constraints.AttachSizeToControl:{%i,%i}, expected:{%i,%i}."
		, reused.Constraints.AttachSizeToControl.x, reused.Constraints.AttachSizeToControl.y, defaults.Constraints.AttachSizeToControl.x, defaults.Constraints.AttachSizeToControl.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_DRAW, reused.Draw.FrameOut != defaults.Draw.FrameOut, "Reused Draw.FrameOut:%u, expected:%u.", (::llc::u2_t)reused.Draw.FrameOut, (::llc::u2_t)defaults.Draw.FrameOut);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_DRAW, reused.Draw.ColorTheme != defaults.Draw.ColorTheme, "Reused Draw.ColorTheme:%i, expected:%i.", reused.Draw.ColorTheme, defaults.Draw.ColorTheme);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_DRAW, reused.Draw.Palettes[0] != defaults.Draw.Palettes[0], "Reused Draw.Palettes[0]:%i, expected:%i.", reused.Draw.Palettes[0], defaults.Draw.Palettes[0]);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_DRAW, reused.Draw.Palettes[9] != defaults.Draw.Palettes[9], "Reused Draw.Palettes[9]:%i, expected:%i.", reused.Draw.Palettes[9], defaults.Draw.Palettes[9]);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_TEXT, reused.Text.Text.size() != defaults.Text.Text.size(), "Reused Text.Text length:%u, expected:%u.", reused.Text.Text.size(), defaults.Text.Text.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_IMAGE, reused.Image.ImageOffset != defaults.Image.ImageOffset, "Reused Images.ImageOffset:{%i,%i}, expected:{%i,%i}.", reused.Image.ImageOffset.x, reused.Image.ImageOffset.y, defaults.Image.ImageOffset.x, defaults.Image.ImageOffset.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_IMAGE, reused.Image.ImageInvertX != defaults.Image.ImageInvertX, "Reused Images.ImageInvertX:%u, expected:%u.", (::llc::u2_t)reused.Image.ImageInvertX, (::llc::u2_t)defaults.Image.ImageInvertX);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_CHILDREN, reused.Children.size() != defaults.Children.size(), "Reused Children[%i] count:%u, expected:%u.", index, reused.Children.size(), defaults.Children.size());
	rtrn 0;
}

GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, ROOT_ORDER, 23, "Root membership and ordering preserve child hierarchy behavior.");

sttc ::llc::err_t testControlRootOrder(::llc::ATestError & errors) {
	::llc::SGUI gui = {};
	cnst auto first = ::llc::controlCreate(gui);
	cnst auto second = ::llc::controlCreate(gui);
	cnst auto third = ::llc::controlCreate(gui);
	if_fail_fe(first); if_fail_fe(second); if_fail_fe(third);
	LLC_TEST_REQUIREF(errors, CONTROL_TABLE_TEST_RESULT_ROOT_ORDER, gui.RootControls.size() != 4, "Expected cursor and three roots.");
	if_fail_fe(::llc::controlToFront(gui, first));
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_ROOT_ORDER, gui.RootControls[3] != first, "Root fronting must append its ID.");
	if_fail_fe(::llc::controlToFront(gui, first));
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_ROOT_ORDER, gui.RootControls.size() != 4, "Repeated fronting must not duplicate a root.");
	if_fail_fe(::llc::controlSetParent(gui, second, first));
	if_fail_fe(::llc::controlSetParent(gui, third, first));
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_ROOT_ORDER, gui.RootControls.size() != 2, "Parented controls must leave roots.");
	if_fail_fe(::llc::controlToFront(gui, second));
	LLC_TEST_REQUIREF(errors, CONTROL_TABLE_TEST_RESULT_ROOT_ORDER, gui.Controls.Children[first].size() != 2, "Child fronting must preserve both children.");
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_ROOT_ORDER, gui.Controls.Children[first][0] != third || gui.Controls.Children[first][1] != second, "Existing child fronting order must remain unchanged.");
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_ROOT_ORDER, gui.RootControls.find(second) >= 0, "Child fronting must not leave a temporary root.");
	if_fail_fe(::llc::controlSetParent(gui, second, ::llc::CID_INVALID));
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_ROOT_ORDER, gui.RootControls[2] != second || gui.Controls.Children[first].size() != 1, "Detaching must append one root and remove one child.");
	if_fail_fe(::llc::controlDelete(gui, first, false));
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_ROOT_ORDER, gui.RootControls.find(first) >= 0 || gui.RootControls.find(third) < 0, "Nonrecursive deletion must remove the root and retain its detached child.");
	cnst auto reused = ::llc::controlCreate(gui);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_REUSE_INDEX, reused != first || gui.RootControls[gui.RootControls.size() - 1] != reused, "Reused control must rejoin roots at the front.");
	if_fail_fe(::llc::controlSetParent(gui, third, reused));
	if_fail_fe(::llc::controlDelete(gui, reused, true));
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_ROOT_ORDER, gui.RootControls.find(reused) >= 0 || gui.RootControls.find(third) >= 0, "Recursive deletion must leave no deleted root IDs.");
	return 0;
}

::llc::err_t test_control_table(::llc::ATestError & errors, [[maybe_unused]] ::llc::vcst_t outputFolder) {
	if_fail_fe(::testControlRootOrder(errors));
	if_fail_fe(::testControlTableEmpty(errors));
	if_fail_fe(::testControlDefaults(errors));
	if_fail_fe(::testControlTableGrowth(errors));
	rtrn ::testControlSlotReuse(errors);
}
