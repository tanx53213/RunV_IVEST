#ifndef BUSINESS_THREAD_H
#define BUSINESS_THREAD_H

// 异步认证用户
void business_auth_user_async(const char *username, const char *password,
                              void (*callback)(bool success, void *user_data),
                              void *user_data);

// 异步注册用户
void business_register_user_async(const char *username, const char *password, const char *email,
                                  void (*callback)(bool success, void *user_data),
                                  void *user_data);

// 异步索引内容
void business_index_content_async(void);

// 异步统计数据
void business_statistics_data_async(void);

// 业务线程主函数
void *business_thread_func(void *arg);

#endif
