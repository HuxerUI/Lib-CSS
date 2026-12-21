#include <huxerui/css.h>
#include <huxerui/huxerui.h>

#include <app_resources.h>

#include <array>
#include <cmath>
#include <numbers>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

using namespace huxerui;
using huxerui::css::Css;
using huxerui::css::CssClass;

const Css sample_style(R"(
  padding: 6px 14px;
  background: linear-gradient(to right, hsl(224 72% 41%) 0%, rgb(29 78 216) 100%);
  color: white;
  font-size: 16px;
  border: 1px solid hsl(224 62% 25%);
  border-radius: 6px 14px;
  box-shadow: 0 3px 7px rgba(15, 31, 66, .25);
  cursor: pointer;
)");

const Css alignment_style(R"(
  width: 264px;
  height: 60px;
  padding: 6px 10px;
  gap: 12px;
  justify-content: space-between;
  align-items: center;
  background-color: rgb(233 240 252);
  border-radius: 8px;
)");

View Sample(std::string_view title, std::string_view declaration, View content) {
  return Column {
    Text(title).With(FontSize(16.0F), Foreground(Color::Rgb(25, 38, 66))),
    Text(declaration).With(FontSize(13.0F), Foreground(Color::Rgb(74, 88, 110))),
    std::move(content),
  }.With(
      Padding(16.0F),
      Spacing(10.0F),
      CrossAlign(CrossAxisAlignment::Start),
      Background(Color::White()),
      Border{.color = Color::Rgb(220, 228, 239)},
      CornerRadius(12.0F)
  );
}

View Examples() {
  return Column {
    Sample("CSS declarations", "Gradient, rounded corners, shadow and pointer cursor",
        Text("Hover here").With(sample_style)),
    Sample("Padding override", ".With(sample_style, Padding(18.0F))",
        Text("Preview").With(sample_style, Padding(18.0F))),
    Sample("Background override", ".With(sample_style, Background(...))",
        Text("Preview").With(sample_style, Background(Color::Rgb(4, 120, 87)))),
    Sample(
        "Packaged styles",
        "Shared variables and interaction rules",
        Row {
          Button("Primary").OnClick([] {}).With(CssClass("button", "primary")),
          Button("Secondary").OnClick([] {}).With(CssClass("secondary")),
        }.With(Spacing(8.0F))
    ),
    Sample(
        "Container alignment",
        "justify-content: space-between; align-items: center",
        Row {
          Text("First").With(sample_style),
          Text("Last").With(sample_style),
        }.With(alignment_style)
    ),
    Sample(
        "Presentation",
        "Opacity, translation, rotation and scale",
        Row {
          Text("Original").With(sample_style),
          Text("Transformed").With(sample_style, CssClass("transformed")),
        }.With(Spacing(20.0F), CrossAlign(CrossAxisAlignment::Center))
    ),
  }.With(Spacing(12.0F), CrossAlign(CrossAxisAlignment::Stretch));
}

struct Gradient {
  const char* name;
  const char* start;
  const char* end;

  std::string Fill() const {
    return std::string("linear-gradient(to right, ") + start + ", " + end + ")";
  }
};

constexpr std::array gradients{
    Gradient{"Violet", "#4831d4", "#aa68f9"}, Gradient{"Ocean", "#1247bb", "#17bee3"},
    Gradient{"Forest", "#006756", "#27bb87"}, Gradient{"Coral", "#b22b58", "#ff8462"},
    Gradient{"Slate", "#202238", "#687998"},
};

View Label(std::string value, float size, Color color) {
  return Text(std::move(value)).Style({Font::System(size).WithWeight(FontWeight::SemiBold), color});
}

View Adjustment(std::string title, State<float> value, float low, float high, std::string unit) {
  return Column {
    Row {
      Label(title, 14, Color::Rgb(33, 40, 62)),
      Spacer(),
      Label(std::to_string(static_cast<int>(value.Get())) + unit, 14, Color::Rgb(80, 93, 122)),
    },
    Slider(value).Range(low, high).Step(1.0F).OnChanged([value](float next) { value = next; }),
  }.With(Spacing(4), CrossAlign(CrossAxisAlignment::Stretch));
}

View FestivalPass(const Css& style, bool compact) {
  return Row {
    Column {
      Label("DESIGN   /   2026", 12, Color::White()),
      Label("Forma", compact ? 38.0F : 52.0F, Color::White()),
      Label("Berlin    •    18 Sep", 14, Color::White()),
    }.With(Spacing(12)),
    Spacer(),
    Canvas([](PaintContext& paint, Size size) {
      const float r = size.width * 0.5F;
      for (int i = 0; i < 32; ++i) {
        const float angle = i * std::numbers::pi_v<float> / 16;
        const auto point = [r](float a, float length) {
          return Point{r + r * length * std::cos(a), r + r * length * std::sin(a)};
        };
        paint.DrawLine(point(angle, 0.36F), point(angle + 0.48F, 0.96F),
                       Color::White(), {.width = r * 0.065F});
      }
    }).With(Frame{.width = compact ? 76.0F : 132.0F, .height = compact ? 76.0F : 132.0F}),
  }.With(CssClass("pass"), style, Frame{.width = compact ? 268.0F : 368.0F},
         Padding(compact ? 18.0F : 28.0F));
}

[[huxerui::composable]]
View Playground() {
  const auto palette = UseState(std::size_t{0});
  const auto radius = UseState(16.0F);
  const auto blur = UseState(20.0F);
  const auto angle = UseState(0.0F);
  const bool stacked = UseViewportClass() != ViewportClass::Expanded;
  const bool compact = UseViewportClass() == ViewportClass::Compact;
  const auto ink = Color::Rgb(28, 35, 57);

  std::vector<View> swatches;
  for (std::size_t i = 0; i < gradients.size(); ++i) {
    const auto fill = Css("background: " + gradients[i].Fill());
    swatches.push_back(Stack {
      Label(palette == i ? "✓" : "", 17, Color::White()),
    }.With(CssClass("swatch"), fill, Align{HorizontalAlignment::Center, VerticalAlignment::Center},
           Semantics{.label = gradients[i].name, .selected = palette == i})
        .OnClick([palette, i] { palette = i; }).Key(i));
  }

  View controls = Column {
    Row {
      Label("Appearance", 17, ink),
      Spacer(),
      Button("Reset").OnClick([=] {
        palette = 0;
        radius = 16.0F;
        blur = 20.0F;
        angle = 0.0F;
      }).With(CssClass("reset")),
    }.With(CrossAlign(CrossAxisAlignment::Center)),
    Divider(),
    Column {
      Label("Gradient", 14, ink),
      Row(std::move(swatches)).With(Spacing(10)),
    }.With(Spacing(12)),
    Adjustment("Corner radius", radius, 0, 48, " px"),
    Adjustment("Shadow blur", blur, 0, 48, " px"),
    Adjustment("Rotation", angle, -12, 12, "°"),
  }.With(CssClass("panel"), stacked ? Frame{} : Frame{.width = 282.0F});

  const std::array<std::pair<std::string, std::string>, 4> rules{{
      {"background", gradients[palette].Fill()},
      {"border-radius", std::to_string(static_cast<int>(radius.Get())) + "px"},
      {"box-shadow", "0 10px " + std::to_string(static_cast<int>(blur.Get())) + "px #24204840"},
      {"transform", "rotate(" + std::to_string(static_cast<int>(angle.Get())) + "deg)"},
  }};
  std::string declarations;
  std::vector<View> source;
  const auto token = [](std::string value, Color color) {
    return Text(std::move(value)).Style({Font::Monospace(13.0F), color});
  };
  source.push_back(token(".pass {", Color::Rgb(197, 164, 255)));
  for (const auto& [property, value] : rules) {
    declarations += property + ": " + value + ";\n";
    source.push_back(Row {
      token("  " + property + ": ", Color::Rgb(130, 210, 255)),
      token(value + ";", Color::Rgb(245, 213, 151)).With(Grow()),
    });
  }
  source.push_back(token("}", Color::Rgb(197, 164, 255)));
  View stage = Stack {
    FestivalPass(Css(declarations), compact),
  }.With(Frame{.height = compact ? 220.0F : 282.0F}, Background(Color::Rgb(231, 235, 245)),
         CornerRadius(16), Align{HorizontalAlignment::Center, VerticalAlignment::Center});
  View code = Column(std::move(source)).With(CssClass("source"));
  if (stacked) {
    return Column{stage, controls, code}.With(Spacing(16), CrossAlign(CrossAxisAlignment::Stretch));
  }
  return Row {
    controls,
    Column{stage, code}.With(Grow(), Spacing(16), CrossAlign(CrossAxisAlignment::Stretch)),
  }.With(Spacing(18), CrossAlign(CrossAxisAlignment::Stretch));
}

View App() {
  const auto tab = UseState(std::size_t{0});
  const bool compact = UseViewportClass() == ViewportClass::Compact;
  View title = Label("CSS studio", 23, Color::Rgb(25, 38, 66));
  View tabs = SegmentedButton({"Playground", "Examples"}, tab)
                  .OnChanged([tab](std::size_t next) { tab = next; });
  return Column {
    compact ? View(Column{title, tabs}.With(Spacing(12))) :
              View(Row{title, Spacer(), tabs}.With(CrossAlign(CrossAxisAlignment::Center))),
    ScrollView(tab == 0 ? Playground() : Examples()).With(Grow(), ScrollBar{}),
  }.With(Padding(compact ? 12.0F : 22.0F), Spacing(18), CrossAlign(CrossAxisAlignment::Stretch),
         Background(Color::Rgb(245, 247, 251)));
}

} // namespace

const huxerui::Application application{
    App,
    {
        .window = {.title = "CSS Preview", .initial_size = {914.0F, 566.0F}},
        .show_debug_overlay = false,
        .application_hooks = {huxerui::css::InstallStyleSheet(app::raw::styles_css)},
    },
};
