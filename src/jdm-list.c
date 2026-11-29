#include "jdm-list.h"
#include <jdm-alloc.h>
#include <jdm-log.h>

struct jdm_list_t {
    jdm_alloc_t* alloc;
    jdm_list_node_t* head;
    jdm_list_node_t* tail;
    sz size;
};

static jdm_list_status_t get_node_at(jdm_list_t* list, jdm_list_node_t** out, sz idx) {
    if (list == JDM_NULL || idx > list->size) {
        return JDM_LIST_ERR_BAD_IDX;
    }
    jdm_list_node_t* n = JDM_NULL;
    if (idx < (list->size/2)) {
        n = list->head;
        for(sz i = 0; i < idx; i++) {
            n = n->next;
        }
    }
    else {
        n = list->tail;
        for(sz i = list->size - 1; i > idx; i--) {
            n = n->prev;
        }
    }
    *out = n;
    return JDM_LIST_OK;
}

static void link_behind(jdm_list_node_t *const target, jdm_list_node_t* after) {
    if(after->next != JDM_NULL) {
        after->next->prev = after->prev;
    }
    if(after->prev != JDM_NULL) {
        after->prev->next = after->next;
    }

    if(target->prev == JDM_NULL) {
        after->prev = JDM_NULL;
        after->next = target;
        target->prev = after;
    }
    else {
        after->prev = target->prev;
        after->prev->next = after;
        after->next = target;
        target->prev = after;
    }
}

jdm_list_t* jdm_list_create(jdm_list_config_t cfg) {
    jdm_list_t* l = jdm_calloc(cfg.alloc, 1, sizeof(jdm_list_t));
    if (l == JDM_NULL) {
        return JDM_NULL;
    }
    l->alloc = cfg.alloc;
    return l;
}

void jdm_list_destroy(jdm_list_t* list) {
    jdm_alloc_t* alloc = list->alloc;
    jdm_list_node_t* curr = list->head;
    while(curr) {
        jdm_list_node_t* next = curr->next;
        jdm_free(alloc, curr);
        curr = next;
    } 
    jdm_free(alloc, list);
}

void jdm_list_print(jdm_list_t* list, jdm_list_print_elem_func_t f) {
    jdm_list_node_t* elem = list->head;
    sz idx = 0;
    while (elem) {
        f(elem->data);
        elem = elem->next;
        idx++;
    }
}

jdm_list_status_t jdm_list_add(jdm_list_t* list, u8* elem) {
    return jdm_list_add_last(list, elem);
}

jdm_list_status_t jdm_list_add_first(jdm_list_t* list, u8* elem) {
    jdm_list_node_t* node = jdm_calloc(list->alloc, 1, sizeof(jdm_list_node_t));
    if (node == JDM_NULL) {
        return JDM_LIST_ERR_ALLOC;
    }
    node->data = elem;
    if (list->size == 0) {
        list->head = node;
        list->tail = node;
    }
    else {
        node->next = list->head;
        list->head->prev = node;
        list->head = node;
    }
    list->size++;
    return JDM_LIST_OK;
}

jdm_list_status_t jdm_list_add_last(jdm_list_t* list, u8* elem) {
    jdm_list_node_t* node = jdm_calloc(list->alloc, 1, sizeof(jdm_list_node_t));
    if (node == JDM_NULL) {
        return JDM_LIST_ERR_ALLOC;
    }
    node->data = elem;
    if (list->size == 0) {
        list->head = node;
        list->tail = node;
    }
    else {
        node->prev = list->tail;
        list->tail->next = node;
        list->tail = node;
    }
    list->size++;
    return JDM_LIST_OK;
}

jdm_list_status_t jdm_list_add_at(jdm_list_t* list, u8* elem, sz idx) {
    jdm_list_status_t s;
    jdm_list_node_t* target = JDM_NULL;
    s = get_node_at(list, &target, idx);
    if(s != JDM_LIST_OK) {
        return s;
    }

    jdm_list_node_t* new_node = jdm_calloc(list->alloc, 1, sizeof(jdm_list_node_t));
    if (new_node == JDM_NULL) {
        return JDM_LIST_ERR_ALLOC;
    }
    new_node->data = elem;
    new_node->prev = JDM_NULL;
    new_node->next = JDM_NULL;
    link_behind(target, new_node);
    if(idx == 0) {
        list->head = new_node;
    }

    list->size++;
    return JDM_LIST_OK;
}

jdm_list_status_t jdm_list_get_first(jdm_list_t* list, u8** out) {
    if(list->head) {
        *out = list->head->data;
        return JDM_LIST_OK;
    }
    return JDM_LIST_ERR_BAD_IDX;
}

jdm_list_status_t jdm_list_get_last(jdm_list_t* list, u8** out) {
    if(list->tail) {
        *out = list->tail->data;
        return JDM_LIST_OK;
    }
    return JDM_LIST_ERR_BAD_IDX;
}

jdm_list_status_t jdm_list_get_at(jdm_list_t* list, u8** out, sz idx) {
    jdm_list_node_t* n = JDM_NULL;
    jdm_list_status_t s;

    s = get_node_at(list, &n, idx);
    if(s != JDM_LIST_OK) {
        return s;
    }

    *out = n->data;
    return JDM_LIST_OK;
}
