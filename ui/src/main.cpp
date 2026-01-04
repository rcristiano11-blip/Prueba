#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QObject>
#include <QString>
#include <QVariantList>

#include "core/GeckoSession.h"
#include "core/TabModel.h"
#include "storage/HistoryStore.h"

class BrowserViewModel : public QObject {
  Q_OBJECT
  Q_PROPERTY(QString url READ url WRITE setUrl NOTIFY urlChanged)
  Q_PROPERTY(QString title READ title NOTIFY titleChanged)
  Q_PROPERTY(QString securityLabel READ securityLabel NOTIFY securityLabelChanged)
  Q_PROPERTY(QVariantList tabs READ tabs NOTIFY tabsChanged)

 public:
  explicit BrowserViewModel(QObject *parent = nullptr)
      : QObject(parent), history_store_("history.sqlite") {
    session_.onLoadStart([this](const dlx::core::NavigationEvent &event) {
      setUrl(QString::fromStdString(event.url));
      setTitle("Loading...");
    });
    session_.onLoadEnd([this](const dlx::core::NavigationEvent &event) {
      setTitle(QString::fromStdString(event.title));
      updateActiveTab(event.title, event.url);
    });
    session_.onSecurityChange([this](dlx::core::SecurityState state) {
      security_label_ = (state == dlx::core::SecurityState::Secure) ? "HTTPS" : "HTTP";
      emit securityLabelChanged();
    });
    session_.onError([this](const std::string &message) {
      setTitle(QString::fromStdString(message));
    });

    history_store_.initialize();
    updateTabs();
  }

  QString url() const { return url_; }
  QString title() const { return title_; }
  QString securityLabel() const { return security_label_; }
  QVariantList tabs() const { return tabs_; }

  Q_INVOKABLE void navigateTo(const QString &value) {
    session_.load(value.toStdString());
    history_store_.addEntry({value.toStdString(), title_.toStdString(), "now"});
  }

  Q_INVOKABLE void goBack() { session_.goBack(); }
  Q_INVOKABLE void goForward() { session_.goForward(); }
  Q_INVOKABLE void reload() { session_.reload(); }
  Q_INVOKABLE void goHome() { session_.goHome(); }

  Q_INVOKABLE void newTab(bool isPrivate) {
    tab_model_.createTab(isPrivate);
    updateTabs();
  }

  Q_INVOKABLE void closeTab(int tabId) {
    tab_model_.closeTab(tabId);
    updateTabs();
  }

  Q_INVOKABLE void activateTab(int tabId) {
    tab_model_.setActiveTab(tabId);
    updateTabs();
  }

  void setUrl(const QString &value) {
    if (url_ == value) {
      return;
    }
    url_ = value;
    emit urlChanged();
  }

 signals:
  void urlChanged();
  void titleChanged();
  void securityLabelChanged();
  void tabsChanged();

 private:
  void setTitle(const QString &value) {
    if (title_ == value) {
      return;
    }
    title_ = value;
    emit titleChanged();
  }

  void updateTabs() {
    QVariantList items;
    for (const auto &tab : tab_model_.tabs()) {
      QVariantMap map;
      map["id"] = tab.id;
      map["title"] = QString::fromStdString(tab.title);
      map["url"] = QString::fromStdString(tab.url);
      map["private"] = tab.is_private;
      map["active"] = (tab.id == tab_model_.activeTab());
      items.append(map);
    }
    tabs_ = items;
    emit tabsChanged();
  }

  void updateActiveTab(const std::string &title, const std::string &url) {
    tab_model_.updateTab(tab_model_.activeTab(), title, url);
    updateTabs();
  }

  dlx::core::GeckoSession session_;
  dlx::core::TabModel tab_model_;
  dlx::storage::HistoryStore history_store_;
  QString url_ = "about:blank";
  QString title_ = "DL X Gecko Core";
  QString security_label_ = "HTTP";
  QVariantList tabs_;
};

int main(int argc, char *argv[]) {
  QGuiApplication app(argc, argv);
  QQmlApplicationEngine engine;

  BrowserViewModel view_model;
  engine.rootContext()->setContextProperty("browserModel", &view_model);
  engine.loadFromModule("DLX", "Main");

  if (engine.rootObjects().isEmpty()) {
    return -1;
  }

  return app.exec();
}

#include "main.moc"

