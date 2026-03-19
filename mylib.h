// Minimal reproduction: include the qlementine headers that trigger the issue.
// Common.hpp has the namespace-level enums.
// ImageUtils.hpp has free functions using Qt Gui types (QPixmap, etc.)
// RadiusesF.hpp has a struct with Q_DECLARE_METATYPE and operator<<
#ifndef MYLIB_H
#define MYLIB_H
#include <oclero/qlementine/Common.hpp>
#include <oclero/qlementine/utils/RadiusesF.hpp>
#include <oclero/qlementine/utils/ImageUtils.hpp>
#endif
