AUTOMAKE_OPTIONS = subdir-objects

AM_CPPFLAGS = \
	-I../include -I$(top_srcdir)/include \
	-I../common -I$(top_srcdir)/common \
	@LIBCERROR_CPPFLAGS@ \
	@LIBCTHREADS_CPPFLAGS@ \
	@LIBCDATA_CPPFLAGS@ \
	@LIBCLOCALE_CPPFLAGS@ \
	@LIBCNOTIFY_CPPFLAGS@ \
	@LIBCSPLIT_CPPFLAGS@ \
	@LIBUNA_CPPFLAGS@ \
	@LIBCFILE_CPPFLAGS@ \
	@LIBCPATH_CPPFLAGS@ \
	@LIBBFIO_CPPFLAGS@ \
	@LIBFCACHE_CPPFLAGS@ \
	@LIBFDATA_CPPFLAGS@ \
	@LIBFDATETIME_CPPFLAGS@ \
	@LIBFWNT_CPPFLAGS@ \
	@LIBFUSE_CPPFLAGS@ \
	@PTHREAD_CPPFLAGS@ \
	@LIBHIBR_DLL_IMPORT@

BUILT_SOURCES = package.m4

check_AUTOTESTS = \
	test_library \
	test_manpages \
	test_tools

check_PROGRAMS = \
	hibr_test_compressed_page_data \
	hibr_test_compressed_page_map \
	hibr_test_debug \
	hibr_test_error \
	hibr_test_file \
	hibr_test_file_internal \
	hibr_test_io_handle \
	hibr_test_notify \
	hibr_test_support \
	hibr_test_tools_getopt \
	hibr_test_tools_hibrinfo \
	hibr_test_tools_hibrmount \
	hibr_test_tools_info_handle \
	hibr_test_tools_mount_file_entry \
	hibr_test_tools_mount_file_system \
	hibr_test_tools_mount_fuse \
	hibr_test_tools_mount_handle \
	hibr_test_tools_output \
	hibr_test_tools_signal

# Libraries with the source under test compiled with functions renamed,
# so that the test programs can replace them
check_LTLIBRARIES = \
	libhibr_test_file_internal.la \
	libhibr_test_tools_hibrinfo.la \
	libhibr_test_tools_hibrmount.la \
	libhibr_test_tools_info_handle.la \
	libhibr_test_tools_mount_file_entry.la \
	libhibr_test_tools_mount_file_system.la \
	libhibr_test_tools_mount_fuse.la \
	libhibr_test_tools_mount_handle.la

libhibr_test_tools_info_handle_la_SOURCES = \
	../hibrtools/info_handle.c

libhibr_test_tools_info_handle_la_CPPFLAGS = \
	$(AM_CPPFLAGS) \
	-ULIBHIBR_DLL_IMPORT \
	-Dlibhibr_file_signal_abort=hibr_test_libhibr_file_signal_abort

libhibr_test_tools_mount_file_entry_la_SOURCES = \
	../hibrtools/mount_file_entry.c

libhibr_test_tools_mount_file_entry_la_CPPFLAGS = \
	$(AM_CPPFLAGS) \
	-ULIBHIBR_DLL_IMPORT \
	-Dmount_file_system_get_file_by_index=hibr_test_mount_file_system_get_file_by_index

libhibr_test_tools_mount_file_system_la_SOURCES = \
	../hibrtools/mount_file_system.c

libhibr_test_tools_mount_file_system_la_CPPFLAGS = \
	$(AM_CPPFLAGS) \
	-ULIBHIBR_DLL_IMPORT \
	-Dlibcdata_array_free=hibr_test_libcdata_array_free \
	-Dlibcdata_array_get_entry_by_index=hibr_test_libcdata_array_get_entry_by_index

libhibr_test_tools_mount_fuse_la_SOURCES = \
	../hibrtools/mount_fuse.c

libhibr_test_tools_mount_fuse_la_CPPFLAGS = \
	$(AM_CPPFLAGS) \
	-ULIBHIBR_DLL_IMPORT \
	-Dmount_file_entry_free=hibr_test_mount_file_entry_free \
	-Dmount_file_entry_get_access_time=hibr_test_mount_file_entry_get_access_time \
	-Dmount_file_entry_get_file_mode=hibr_test_mount_file_entry_get_file_mode \
	-Dmount_file_entry_get_inode_change_time=hibr_test_mount_file_entry_get_inode_change_time \
	-Dmount_file_entry_get_modification_time=hibr_test_mount_file_entry_get_modification_time \
	-Dmount_file_entry_get_name=hibr_test_mount_file_entry_get_name \
	-Dmount_file_entry_get_name_size=hibr_test_mount_file_entry_get_name_size \
	-Dmount_file_entry_get_parent_file_entry=hibr_test_mount_file_entry_get_parent_file_entry \
	-Dmount_file_entry_get_size=hibr_test_mount_file_entry_get_size \
	-Dmount_handle_close=hibr_test_mount_handle_close \
	-Dmount_handle_free=hibr_test_mount_handle_free

libhibr_test_tools_mount_handle_la_SOURCES = \
	../hibrtools/mount_handle.c

libhibr_test_tools_mount_handle_la_CPPFLAGS = \
	$(AM_CPPFLAGS) \
	-ULIBHIBR_DLL_IMPORT \
	-Dlibhibr_file_free=hibr_test_libhibr_file_free \
	-Dmount_file_system_free=hibr_test_mount_file_system_free \
	-Dmount_file_system_get_file_by_index=hibr_test_mount_file_system_get_file_by_index

libhibr_test_file_internal_la_SOURCES = \
	../libhibr/libhibr_file.c \
	../libhibr/libhibr_support.c

libhibr_test_file_internal_la_CPPFLAGS = \
	-DLOCALEDIR=\"$(datadir)/locale\" \
	$(AM_CPPFLAGS) \
	-ULIBHIBR_DLL_IMPORT \
	-Dlibbfio_handle_free=hibr_test_libbfio_handle_free \
	-Dlibfcache_cache_free=hibr_test_libfcache_cache_free \
	-Dlibfdata_list_free=hibr_test_libfdata_list_free \
	-Dlibfdata_list_get_element_value_at_offset=hibr_test_libfdata_list_get_element_value_at_offset \
	-Dlibhibr_compressed_page_data_free=hibr_test_libhibr_compressed_page_data_free \
	-Dlibhibr_compressed_page_map_free=hibr_test_libhibr_compressed_page_map_free \
	-Dlibhibr_io_handle_free=hibr_test_libhibr_io_handle_free

libhibr_test_tools_hibrinfo_la_SOURCES = \
	../hibrtools/hibrinfo.c

libhibr_test_tools_hibrinfo_la_CPPFLAGS = \
	$(AM_CPPFLAGS) \
	-ULIBHIBR_DLL_IMPORT \
	-Dclose=hibr_test_close \
	-Dhibrtools_getopt_get_options_string=hibr_test_hibrtools_getopt_get_options_string \
	-Dhibrtools_output_initialize=hibr_test_hibrtools_output_initialize \
	-Dinfo_handle_close=hibr_test_info_handle_close \
	-Dinfo_handle_file_fprint=hibr_test_info_handle_file_fprint \
	-Dinfo_handle_free=hibr_test_info_handle_free \
	-Dinfo_handle_initialize=hibr_test_info_handle_initialize \
	-Dinfo_handle_open_input=hibr_test_info_handle_open_input \
	-Dinfo_handle_signal_abort=hibr_test_info_handle_signal_abort \
	-Dlibclocale_initialize=hibr_test_libclocale_initialize \
	-Dmain=hibr_test_hibrinfo_main \
	-Dwmain=hibr_test_hibrinfo_wmain

libhibr_test_tools_hibrmount_la_SOURCES = \
	../hibrtools/hibrmount.c

libhibr_test_tools_hibrmount_la_CPPFLAGS = \
	$(AM_CPPFLAGS) \
	-ULIBHIBR_DLL_IMPORT \
	-Dclose=hibr_test_close \
	-Dfuse_daemonize=hibr_test_fuse_daemonize \
	-Dfuse_destroy=hibr_test_fuse_destroy \
	-Dfuse_loop=hibr_test_fuse_loop \
	-Dfuse_mount=hibr_test_fuse_mount \
	-Dfuse_new_30=hibr_test_fuse_new \
	-Dfuse_new_31=hibr_test_fuse_new \
	-D_fuse_new_30=hibr_test_fuse_new_with_version \
	-D_fuse_new_31=hibr_test_fuse_new_with_version \
	-Dfuse_opt_add_arg=hibr_test_fuse_opt_add_arg \
	-Dfuse_opt_free_args=hibr_test_fuse_opt_free_args \
	-Dfuse_unmount=hibr_test_fuse_unmount \
	-Dhibrtools_getopt_get_options_string=hibr_test_hibrtools_getopt_get_options_string \
	-Dhibrtools_output_initialize=hibr_test_hibrtools_output_initialize \
	-Dlibclocale_initialize=hibr_test_libclocale_initialize \
	-Dmain=hibr_test_hibrmount_main \
	-Dmount_handle_free=hibr_test_mount_handle_free \
	-Dmount_handle_initialize=hibr_test_mount_handle_initialize \
	-Dmount_handle_open=hibr_test_mount_handle_open \
	-Dmount_handle_set_path_prefix=hibr_test_mount_handle_set_path_prefix \
	-Dmount_handle_signal_abort=hibr_test_mount_handle_signal_abort \
	-Dwmain=hibr_test_hibrmount_wmain

hibr_test_compressed_page_data_SOURCES = \
	hibr_test_compressed_page_data.c \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h \
	hibr_test_unused.h

hibr_test_compressed_page_data_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_compressed_page_map_SOURCES = \
	hibr_test_compressed_page_map.c \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h \
	hibr_test_unused.h

hibr_test_compressed_page_map_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_debug_SOURCES = \
	hibr_test_debug.c \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_unused.h

hibr_test_debug_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_error_SOURCES = \
	hibr_test_error.c \
	hibr_test_libhibr.h \
	hibr_test_macros.h \
	hibr_test_unused.h

hibr_test_error_LDADD = \
	../libhibr/libhibr.la

hibr_test_file_SOURCES = \
	hibr_test_file.c \
	hibr_test_function_hooks.c hibr_test_function_hooks.h \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_getopt.c hibr_test_getopt.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libcnotify.h \
	hibr_test_libfcache.h \
	hibr_test_libfdata.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h

hibr_test_file_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	@LIBFCACHE_LIBADD@ \
	@LIBFDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

hibr_test_file_internal_SOURCES = \
	../libhibr/libhibr_compressed_page_data.c \
	../libhibr/libhibr_compressed_page_map.c \
	../libhibr/libhibr_debug.c \
	../libhibr/libhibr_error.c \
	../libhibr/libhibr_i18n.c \
	../libhibr/libhibr_io_handle.c \
	../libhibr/libhibr_notify.c \
	hibr_test_file_internal.c \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libfcache.h \
	hibr_test_libfdata.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h \
	hibr_test_unused.h

# The library sources are linked statically, so that their internal functions
# can be replaced
hibr_test_file_internal_CPPFLAGS = \
	-DLOCALEDIR=\"$(datadir)/locale\" \
	$(AM_CPPFLAGS) \
	-ULIBHIBR_DLL_IMPORT

hibr_test_file_internal_LDADD = \
	libhibr_test_file_internal.la \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBFWNT_LIBADD@ \
	@LIBFDATETIME_LIBADD@ \
	@LIBFDATA_LIBADD@ \
	@LIBFCACHE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@ \
	@LIBINTL@

hibr_test_io_handle_SOURCES = \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_io_handle.c \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libfcache.h \
	hibr_test_libfdata.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h \
	hibr_test_unused.h

hibr_test_io_handle_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBFDATA_LIBADD@ \
	@LIBFCACHE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_notify_SOURCES = \
	hibr_test_function_hooks.c hibr_test_function_hooks.h \
	hibr_test_libcerror.h \
	hibr_test_libhibr.h \
	hibr_test_macros.h \
	hibr_test_notify.c \
	hibr_test_unused.h

hibr_test_notify_LDADD = \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_support_SOURCES = \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_getopt.c hibr_test_getopt.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libcnotify.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h \
	hibr_test_support.c

hibr_test_support_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_tools_getopt_SOURCES = \
	../hibrtools/hibrtools_getopt.c ../hibrtools/hibrtools_getopt.h \
	hibr_test_macros.h \
	hibr_test_tools_getopt.c \
	hibr_test_unused.h

hibr_test_tools_getopt_LDADD = \
	@LIBCNOTIFY_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_tools_hibrinfo_SOURCES = \
	../hibrtools/hibrtools_getopt.c ../hibrtools/hibrtools_getopt.h \
	../hibrtools/hibrtools_output.c ../hibrtools/hibrtools_output.h \
	../hibrtools/info_handle.c ../hibrtools/info_handle.h \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h \
	hibr_test_tools_hibrinfo.c \
	hibr_test_unused.h

hibr_test_tools_hibrinfo_LDADD = \
	libhibr_test_tools_hibrinfo.la \
	@LIBBFIO_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@ \
	@LIBINTL@

hibr_test_tools_hibrmount_SOURCES = \
	../hibrtools/hibrtools_getopt.c ../hibrtools/hibrtools_getopt.h \
	../hibrtools/hibrtools_output.c ../hibrtools/hibrtools_output.h \
	../hibrtools/mount_dokan.c ../hibrtools/mount_dokan.h \
	../hibrtools/mount_file_entry.c ../hibrtools/mount_file_entry.h \
	../hibrtools/mount_file_system.c ../hibrtools/mount_file_system.h \
	../hibrtools/mount_fuse.c ../hibrtools/mount_fuse.h \
	../hibrtools/mount_handle.c ../hibrtools/mount_handle.h \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h \
	hibr_test_tools_hibrmount.c \
	hibr_test_unused.h

hibr_test_tools_hibrmount_LDADD = \
	libhibr_test_tools_hibrmount.la \
	@LIBFUSE_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@ \
	@LIBINTL@

hibr_test_tools_info_handle_SOURCES = \
	../hibrtools/info_handle.h \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h \
	hibr_test_tools_info_handle.c \
	hibr_test_unused.h

hibr_test_tools_info_handle_LDADD = \
	libhibr_test_tools_info_handle.la \
	@LIBBFIO_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_tools_mount_file_entry_SOURCES = \
	../hibrtools/mount_file_entry.h \
	../hibrtools/mount_file_system.c ../hibrtools/mount_file_system.h \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h \
	hibr_test_tools_mount_file_entry.c \
	hibr_test_unused.h

hibr_test_tools_mount_file_entry_LDADD = \
	libhibr_test_tools_mount_file_entry.la \
	@LIBBFIO_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_tools_mount_file_system_SOURCES = \
	../hibrtools/mount_file_system.h \
	hibr_test_function_hooks.c hibr_test_function_hooks.h \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h \
	hibr_test_tools_mount_file_system.c \
	hibr_test_unused.h

hibr_test_tools_mount_file_system_LDADD = \
	libhibr_test_tools_mount_file_system.la \
	@LIBBFIO_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_tools_mount_fuse_SOURCES = \
	../hibrtools/mount_file_entry.c ../hibrtools/mount_file_entry.h \
	../hibrtools/mount_file_system.c ../hibrtools/mount_file_system.h \
	../hibrtools/mount_fuse.h \
	../hibrtools/mount_handle.c ../hibrtools/mount_handle.h \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h \
	hibr_test_tools_mount_fuse.c \
	hibr_test_unused.h

hibr_test_tools_mount_fuse_LDADD = \
	libhibr_test_tools_mount_fuse.la \
	@LIBBFIO_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@ \
	@LIBFUSE_LIBADD@

hibr_test_tools_mount_handle_SOURCES = \
	../hibrtools/mount_file_entry.c ../hibrtools/mount_file_entry.h \
	../hibrtools/mount_file_system.c ../hibrtools/mount_file_system.h \
	../hibrtools/mount_handle.h \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libcpath.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h \
	hibr_test_tools_mount_handle.c \
	hibr_test_unused.h

hibr_test_tools_mount_handle_LDADD = \
	libhibr_test_tools_mount_handle.la \
	@LIBBFIO_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_tools_output_SOURCES = \
	../hibrtools/hibrtools_output.c ../hibrtools/hibrtools_output.h \
	hibr_test_function_hooks.c hibr_test_function_hooks.h \
	hibr_test_libcerror.h \
	hibr_test_macros.h \
	hibr_test_tools_output.c \
	hibr_test_unused.h

hibr_test_tools_output_LDADD = \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@ \
	@LIBINTL@

hibr_test_tools_signal_SOURCES = \
	../hibrtools/hibrtools_signal.c ../hibrtools/hibrtools_signal.h \
	hibr_test_function_hooks.c hibr_test_function_hooks.h \
	hibr_test_libcerror.h \
	hibr_test_macros.h \
	hibr_test_tools_signal.c \
	hibr_test_unused.h

hibr_test_tools_signal_LDADD = \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

AUTOM4TE = autom4te
AUTOTEST = $(AUTOM4TE) --language=autotest

SUFFIXES = .at

.at:
	$(AM_V_GEN)rm -f $@ $@.tmp; \
	$(AUTOTEST) -I '$(srcdir)' -o $@.tmp $< && \
	mv $@.tmp $@

atconfig: $(top_builddir)/config.status
	cd $(top_builddir) && $(SHELL) ./config.status tests/$@

check-build: $(check_PROGRAMS)

check-local: $(check_AUTOTESTS)
	@fail=0; \
	for test_suite in $(check_AUTOTESTS); do \
		$(AM_TESTS_ENVIRONMENT) $(SHELL) "./$$test_suite" $(TESTSUITEFLAGS) || fail=1; \
		echo ""; \
	done; \
	exit $$fail

clean-local:
	for test_suite in $(check_AUTOTESTS); do \
		test ! -f "$$test_suite" || $(SHELL) "./$$test_suite" --clean; \
	done

package.m4: $(top_srcdir)/configure.ac
	$(AM_V_GEN):; \
	{ \
	  echo 'm4_define([AT_PACKAGE_NAME], [$(PACKAGE_NAME)])' ; \
	  echo 'm4_define([AT_PACKAGE_TARNAME], [$(PACKAGE_TARNAME)])' ; \
	  echo 'm4_define([AT_PACKAGE_VERSION], [$(PACKAGE_VERSION)])' ; \
	  echo 'm4_define([AT_PACKAGE_STRING], [$(PACKAGE_STRING)])' ; \
	  echo 'm4_define([AT_PACKAGE_BUGREPORT], [$(PACKAGE_BUGREPORT)])' ; \
	} > $@

test_inputs_libhibr.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) libhibr

test_inputs_hibrinfo.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) hibrinfo

test_library: \
	package.m4 \
	test_inputs_libhibr.at \
	test_library.at \
	test_macros.at

test_manpages: \
	package.m4 \
	test_manpages.at

test_tools: \
	package.m4 \
	test_inputs_hibrinfo.at \
	test_macros.at \
	test_tools.at

EXTRA_DIST = \
	data/file.1 \
	generate_test_inputs.sh \
	package.m4 \
	test_library.at \
	test_macros.at \
	test_manpages.at \
	test_tools.at

CLEANFILES = \
	$(check_AUTOTESTS) \
	*.exe \
	*.tmp \
	hibr_test_*.log \
	hibr_test_*.tmp \
	notify_stream.log \
	test_inputs_*.at

DISTCLEANFILES = \
	*.log \
	atconfig \
	Makefile \
	Makefile.in

