#include "plist.h"

static bool should_load_tweak(plist_object_t *plist, bool load_ui_bundles, char *exec_name) {
    plist_object_t *filter = plist_dict_get(plist, "Filter");
    if (!plist_object_is_dict(filter)) return false;

    plist_object_t *bundles = plist_dict_get(filter, "Bundles");
    if (plist_object_is_array(bundles)) {
        for (uint16_t i = 0; i < bundles->array.count; i++) {
            plist_object_t *current_bundle = plist_array_get(bundles, i);
            if (!plist_object_is_string(current_bundle)) continue;

            if (bundle_id_loaded(plist_get_string(current_bundle))) {
                if (!is_ui_bundle(plist_get_string(current_bundle))) {
                    return true;
                }

                if (load_ui_bundles) {
                    return true;
                }
            } 
        }
    }

    plist_object_t *executables = plist_dict_get(filter, "Executables");
    if (plist_object_is_array(executables)) {
        for (uint16_t i = 0; i < executables->array.count; i++) {
            plist_object_t *current_executable = plist_array_get(executables, i);
            if (!plist_object_is_string(current_executable)) continue;

            if (strcmp(plist_get_string(current_executable), exec_name) == 0) {
                return true;
            }
        }
    }

    plist_object_t *classes = plist_dict_get(filter, "Classes");
    if (plist_object_is_array(classes)) {
        for (uint16_t i = 0; i < classes->array.count; i++) {
            plist_object_t *current_class = plist_array_get(classes, i);
            if (!plist_object_is_string(current_class)) continue;

            if (objc_getClass(plist_get_string(current_class)) != NULL) {
                return true;
            }
        }
    }
    return false;
}

int main(void) {
    plist_object_t *plist = plist_open("tweak.plist", NULL, 0);
    bool result = should_load_tweak(plist, true, "plist_parser");
    plist_close(plist);

    return result ? 0 : -1;
}


