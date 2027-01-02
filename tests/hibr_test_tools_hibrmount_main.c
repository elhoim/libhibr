/*
 * The hibrmount source with the FUSE functions replaced, for the hibrmount test program
 *
 * Copyright (C) 2012-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <types.h>

#include "../hibrtools/mount_fuse.h"

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

int hibr_test_fuse_opt_add_arg(
     struct fuse_args *arguments,
     const char *argument );

void hibr_test_fuse_opt_free_args(
      struct fuse_args *arguments );

#if defined( HAVE_LIBFUSE3 )

struct fuse *hibr_test_fuse_new(
              struct fuse_args *arguments,
              const struct fuse_operations *operations,
              size_t operations_size,
              void *private_data );

int hibr_test_fuse_mount(
     struct fuse *fuse_handle,
     const char *mount_point );

void hibr_test_fuse_unmount(
      struct fuse *fuse_handle );

#else

struct fuse *hibr_test_fuse_new(
              struct fuse_chan *fuse_channel,
              struct fuse_args *arguments,
              const struct fuse_operations *operations,
              size_t operations_size,
              void *private_data );

struct fuse_chan *hibr_test_fuse_mount(
                   const char *mount_point,
                   struct fuse_args *arguments );

void hibr_test_fuse_unmount(
      const char *mount_point,
      struct fuse_chan *fuse_channel );

#endif /* defined( HAVE_LIBFUSE3 ) */

int hibr_test_fuse_daemonize(
     int foreground );

int hibr_test_fuse_loop(
     struct fuse *fuse_handle );

void hibr_test_fuse_destroy(
      struct fuse *fuse_handle );

/* The FUSE functions are renamed after the FUSE headers are included, since
 * it depends on the platform and version if these are functions or macros
 */
#undef fuse_daemonize
#undef fuse_destroy
#undef fuse_loop
#undef fuse_mount
#undef fuse_new
#undef fuse_opt_add_arg
#undef fuse_opt_free_args
#undef fuse_unmount

#define fuse_daemonize      hibr_test_fuse_daemonize
#define fuse_destroy        hibr_test_fuse_destroy
#define fuse_loop           hibr_test_fuse_loop
#define fuse_mount          hibr_test_fuse_mount
#define fuse_new            hibr_test_fuse_new
#define fuse_opt_add_arg    hibr_test_fuse_opt_add_arg
#define fuse_opt_free_args  hibr_test_fuse_opt_free_args
#define fuse_unmount        hibr_test_fuse_unmount

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

#include "../hibrtools/hibrmount.c"
