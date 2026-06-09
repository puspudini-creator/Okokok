int32_t (*orig_ANativeWindow_getWidth)(ANativeWindow *window);
int32_t _ANativeWindow_getWidth(ANativeWindow *window)
{
screenWidth = orig_ANativeWindow_getWidth(window);
return orig_ANativeWindow_getWidth(window);
}


int32_t (*orig_ANativeWindow_getHeight)(ANativeWindow *window);
int32_t _ANativeWindow_getHeight(ANativeWindow *window)
{
screenHeight = orig_ANativeWindow_getHeight(window);
return orig_ANativeWindow_getHeight(window);
}        

