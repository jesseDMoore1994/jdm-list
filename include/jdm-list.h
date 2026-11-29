#ifndef JDM_LIST_H
#define JDM_LIST_H

#include <jdm-alloc.h>
#include <jdm-defs.h>

typedef enum {
    JDM_LIST_OK = 0,
    JDM_LIST_ERR_ALLOC,
    JDM_LIST_ERR_BAD_IDX,
} jdm_list_status_t;

typedef struct jdm_list_t jdm_list_t;
typedef struct jdm_list_node_t {
    u8* data;
    struct jdm_list_node_t* next;
    struct jdm_list_node_t* prev;
} jdm_list_node_t ;

typedef struct jdm_list_config_t {
    jdm_alloc_t* alloc;
} jdm_list_config_t ;

typedef void (*jdm_list_print_elem_func_t)(u8* elem);

jdm_list_t* jdm_list_create(jdm_list_config_t cfg);
void jdm_list_destroy(jdm_list_t* list);
void jdm_list_print(jdm_list_t* list, jdm_list_print_elem_func_t f);
jdm_list_status_t jdm_list_add(jdm_list_t* list, u8* elem);
jdm_list_status_t jdm_list_add_first(jdm_list_t* list, u8* elem);
jdm_list_status_t jdm_list_add_last(jdm_list_t* list, u8* elem);
jdm_list_status_t jdm_list_add_at(jdm_list_t* list, u8* elem, sz idx);
jdm_list_status_t jdm_list_get_first(jdm_list_t* list, u8** out);
jdm_list_status_t jdm_list_get_last(jdm_list_t* list, u8** out);
jdm_list_status_t jdm_list_get_at(jdm_list_t* list, u8** out, sz idx);


#endif // JDM_LIST_H
