#include "core/GeckoSession.h"

namespace dlx::core {

GeckoSession::GeckoSession() = default;

void GeckoSession::load(const std::string &url) {
  current_url_ = url;
  if (load_start_) {
    load_start_({current_url_, ""});
  }
  if (security_) {
    security_(url.starts_with("https") ? SecurityState::Secure : SecurityState::Insecure);
  }
  if (load_end_) {
    load_end_({current_url_, "DL X Gecko Core"});
  }
}

void GeckoSession::goBack() {
  if (error_) {
    error_("History stack not implemented yet.");
  }
}

void GeckoSession::goForward() {
  if (error_) {
    error_("History stack not implemented yet.");
  }
}

void GeckoSession::reload() {
  if (!current_url_.empty()) {
    load(current_url_);
    return;
  }
  load(home_url_);
}

void GeckoSession::goHome() {
  load(home_url_);
}

void GeckoSession::onLoadStart(EventCallback callback) {
  load_start_ = std::move(callback);
}

void GeckoSession::onLoadEnd(EventCallback callback) {
  load_end_ = std::move(callback);
}

void GeckoSession::onError(ErrorCallback callback) {
  error_ = std::move(callback);
}

void GeckoSession::onSecurityChange(SecurityCallback callback) {
  security_ = std::move(callback);
}

const std::string &GeckoSession::currentUrl() const {
  return current_url_;
}

}  // namespace dlx::core

