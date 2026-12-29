#include "ardia/desktop/ac_desktop_private_links.h"

#include <cstddef>
#include <utility>

#include "ardia/desktop/ac_desktop_tab_observer.h"
#include "base/no_destructor.h"
#include "content/public/browser/web_contents.h"
#include "url/gurl.h"

extern bool (*g_ardia_linux_off_the_record_navigation)(
    content::WebContents* source,
    const GURL& url);

namespace ardia::desktop {

namespace {

constexpr size_t kLongestPrivateLink = 32 * 1024;

base::RepeatingCallback<void(base::DictValue)>& Bridge() {
  static base::NoDestructor<base::RepeatingCallback<void(base::DictValue)>>
      bridge;
  return *bridge;
}

bool OpenPrivateLink(content::WebContents* source, const GURL& url) {
  if (!source || !url.is_valid() ||
      !(url.SchemeIsHTTPOrHTTPS() || url.SchemeIsFile()) ||
      url.spec().size() > kLongestPrivateLink) {
    return false;
  }
  DesktopTabObserver* tab = DesktopTabObserver::FromWebContents(source);
  if (tab && !tab->key().empty()) {
    base::DictValue link;
    link.Set("url", url.spec());
    link.Set("disposition", "incognito");
    link.Set("userGesture", true);
    tab->Send("openWindow", std::move(link));
    return true;
  }
  base::ListValue urls;
  urls.Append(url.spec());
  base::DictValue window;
  window.Set("event", "openWindow");
  window.Set("private", true);
  window.Set("urls", std::move(urls));
  Bridge().Run(std::move(window));
  return true;
}

}

void InstallDesktopPrivateLinks(
    base::RepeatingCallback<void(base::DictValue)> emit_bridge) {
  Bridge() = std::move(emit_bridge);
  g_ardia_linux_off_the_record_navigation = &OpenPrivateLink;
}

}
