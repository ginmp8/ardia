#ifndef ARDIA_DESKTOP_AC_DESKTOP_PRIVATE_LINKS_H_
#define ARDIA_DESKTOP_AC_DESKTOP_PRIVATE_LINKS_H_

#include "base/functional/callback.h"
#include "base/values.h"

namespace ardia::desktop {

void InstallDesktopPrivateLinks(
    base::RepeatingCallback<void(base::DictValue)> emit_bridge);

}

#endif
