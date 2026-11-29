#include "jdm-list.h"
#include <jdm-log.h>

typedef struct test_ctx {
  jdm_alloc_t* alloc;
  jdm_list_t* list;
} test_ctx;

static test_ctx get_test_ctx(void) {
  jdm_alloc_t* a = jdm_alloc_create((jdm_alloc_config_t) {
    .type = JDM_ALLOC_SYSTEM
  });
  jdm_list_t* l = jdm_list_create((jdm_list_config_t) {
    .alloc = a
  });
  return (test_ctx) {
    .alloc = a,
    .list = l,
  };
}

void destroy_test_ctx(test_ctx ctx) {
  jdm_list_destroy(ctx.list);
  jdm_alloc_destroy(ctx.alloc);
}

static b8 test_jdm_list_create_destroy(void) {
  test_ctx ctx = get_test_ctx();
  destroy_test_ctx(ctx);
  return JDM_TRUE;
}

static void print_u64(u8* elem) {
  JDM_LOG_DEBUG("elem->data: %zu", *(u64*)elem);
}

static b8 test_jdm_list_add(void) {
  test_ctx ctx = get_test_ctx();
  jdm_list_status_t s;
  u64 a, b, c, d;
  a = 1;
  b = 2;
  c = 3;
  d = 4;

  s = jdm_list_add(ctx.list, (u8*)&c);
  s = jdm_list_add_first(ctx.list, (u8*)&b);
  s = jdm_list_add_first(ctx.list, (u8*)&a);
  // jdm_list_print(ctx.list, print_u64);
  s = jdm_list_add_at(ctx.list, (u8*)&d, 0);
  // jdm_list_print(ctx.list, print_u64);

  u64* out = JDM_NULL;
  s = jdm_list_get_at(ctx.list, (u8**)&out, 0);
  if(*out != 4) {
    JDM_LOG_ERROR("element 0 not correct");
    return JDM_FALSE;
  }
  s = jdm_list_get_at(ctx.list, (u8**)&out, 1);
  if(*out != 1) {
    JDM_LOG_ERROR("element 1 not correct");
    return JDM_FALSE;
  }
  s = jdm_list_get_at(ctx.list, (u8**)&out, 2);
  if(*out != 2) {
    JDM_LOG_ERROR("element 2 not correct");
    return JDM_FALSE;
  }
  s = jdm_list_get_at(ctx.list, (u8**)&out, 3);
  if(*out != 3) {
    JDM_LOG_ERROR("element 2 not correct");
    return JDM_FALSE;
  }
  s = jdm_list_get_first(ctx.list, (u8**)&out);
  if(*out != 4) {
    JDM_LOG_ERROR("first element not correct");
    return JDM_FALSE;
  }
  s = jdm_list_get_last(ctx.list, (u8**)&out);
  if(*out != 3) {
    JDM_LOG_ERROR("last element not correct");
    return JDM_FALSE;
  }

  destroy_test_ctx(ctx);
  return JDM_TRUE;
}

int main() {
  jdm_log_init();
  if(test_jdm_list_create_destroy() != JDM_TRUE) {
    JDM_LOG_ERROR("test_jdm_list_create_destroy failed...");
    return 1;
  }
  if(test_jdm_list_add() != JDM_TRUE) {
    JDM_LOG_ERROR("test_jdm_list_add failed...");
    return 1;
  }
  jdm_log_cleanup();
}
