#pragma once

#include <functional>
#include <string>

namespace dlx::core {

enum class SecurityState {
  Insecure,
  Secure,
  MixedContent
};

struct NavigationEvent {
  std::string url;
  std::string title;
};

class GeckoSession {
 public:
  using EventCallback = std::function<void(const NavigationEvent &)>;
  using ErrorCallback = std::function<void(const std::string &)>;
  using SecurityCallback = std::function<void(SecurityState)>;

  GeckoSession();

  void load(const std::string &url);
  void goBack();
  void goForward();
  void reload();
  void goHome();

  void onLoadStart(EventCallback callback);
  void onLoadEnd(EventCallback callback);
  void onError(ErrorCallback callback);
  void onSecurityChange(SecurityCallback callback);

  const std::string &currentUrl() const;

 private:
  std::string current_url_;
  std::string home_url_ = "https://example.org";
  EventCallback load_start_;
  EventCallback load_end_;
  ErrorCallback error_;
  SecurityCallback security_;
};

}  // namespace dlx::core

