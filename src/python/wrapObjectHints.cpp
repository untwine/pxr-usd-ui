//
// Copyright 2025 Pixar
//
// Licensed under the terms set forth in the LICENSE.txt file available at
// https://openusd.org/license.
//

#include <pxr/usdUI/pxr.h>
#include <pxr/usdUI/objectHints.h>

#include <pxr/tf/pyContainerConversions.h>
#include <pxr/tf/pyResultConversions.h>
#include <pxr/tf/pyStaticTokens.h>

#include <pxr/boost/python/class.hpp>
#include <pxr/boost/python/operators.hpp>

#include <vector>

USDUI_NAMESPACE_USING_DIRECTIVE

using namespace pxr_boost::python;

void wrapUsdUIObjectHints()
{
    TF_PY_WRAP_PUBLIC_TOKENS(
        "HintKeys", UsdUIHintKeys, USDUI_HINT_KEYS);

    using This = UsdUIObjectHints;

    class_<This> clsObj("ObjectHints");
    clsObj
        .def(init<UsdObject>(arg("obj")))

        .def(self == self)
        .def(self != self)
        .def(!self)

        .def("GetObject", &This::GetObject,
             return_value_policy<return_by_value>())

        .def("GetDisplayName", &This::GetDisplayName)
        .def("SetDisplayName", &This::SetDisplayName,
             arg("name"))

        .def("GetHidden", &This::GetHidden)
        .def("SetHidden", &This::SetHidden,
             arg("hidden"))
        ;

    TfPyRegisterStlSequencesFromPython<This>();
    to_python_converter<
        std::vector<This>,
        TfPySequenceToPython<std::vector<This>>>();
}
