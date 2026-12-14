//
// Copyright 2016 Pixar
//
// Licensed under the terms set forth in the LICENSE.txt file available at
// https://openusd.org/license.
//
#include <pxr/usdUI/pxr.h>
#include <pxr/tf/pyModule.h>

USDUI_NAMESPACE_USING_DIRECTIVE

TF_WRAP_MODULE
{
    TF_WRAP(UsdUIObjectHints);
    TF_WRAP(UsdUIPrimHints);
    TF_WRAP(UsdUIPropertyHints);
    TF_WRAP(UsdUIAttributeHints);

    // Generated Schema classes.  Do not remove or edit the following line.
    #include "generatedSchema.module.h"
}
