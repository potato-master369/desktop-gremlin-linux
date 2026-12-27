#include "../defines.h"
#include "../trace.h"
#include "payload.h"
#include <getopt.h>
#include <glib-object.h>
#include <glib.h>
#include <gtk/gtk.h>
#include <string.h>
#include <sys/types.h>

static void usage(void) __attribute__((noreturn));
void old_activate(GtkApplication *app, gpointer user_data);
static void finish_callback(gpointer);
GtkWidget *w, *vbox, *nextb, *cancelb;
int oflag = 0;
char *checkout_ver_o = NULL;
struct inst_state {
  char log[2048];
  int step;
  _Bool err;
} idata;

static gboolean update_ui_callback(gpointer);

static gpointer stage_3_thread(gpointer user_data);

static void stage_3(gpointer user_data) {
  (void)user_data;
  gtk_widget_set_sensitive(nextb, FALSE);
  idata.err = false;
  idata.log[0] = '\0'; // clear string
  g_thread_new("stage3_thread", stage_3_thread, NULL);
}

static void stage_2(gpointer user_data) {
  (void)user_data;
  gtk_widget_set_visible(cancelb, FALSE);
  GtkWidget *label = gtk_widget_get_first_child(
      gtk_widget_get_first_child(gtk_widget_get_first_child(vbox)));
  strcpy(idata.log, "<b>Checking for dependencies...</b>\n");
  int result = 0;
  _Bool fail = false;
  gtk_label_set_markup(GTK_LABEL(label), idata.log);
  result = depcheck(DEP_GCC);
  if (result != 0) {
    strncat(idata.log,
            "CC not found!\nIf your system does not create a symlink or binary "
            "called \"cc\" in PATH, please make one yourself.\n",
            sizeof(idata.log) - strlen(idata.log) - 1);
    fail = true;
  }
  result = depcheck(DEP_PKGCONFIG);
  if (result != 0) {
    strncat(idata.log, "pkg-config (pkgconf) not found!\n",
            sizeof(idata.log) - strlen(idata.log) - 1);
    fail = true;
  }
  result = depcheck(DEP_GIT);
  if (result != 0) {
    strncat(idata.log, "git not found!\n",
            sizeof(idata.log) - strlen(idata.log) - 1);
    fail = true;
  }
  result = depcheck(DEP_GTK4);
  if (result != 0) {
    strncat(idata.log, "GTK4 not found!\n",
            sizeof(idata.log) - strlen(idata.log) - 1);
    fail = true;
  }
  result = depcheck(DEP_X11);
  if (result != 0) {
    strncat(idata.log, "X11 headers not found!\n",
            sizeof(idata.log) - strlen(idata.log) - 1);
    fail = true;
  }
  result = depcheck(DEP_GTK4_LAYERSHELL);
  if (result != 0) {
    strncat(idata.log,
            "gtk4-layer-shell (optional; can build without) not found!\n",
            sizeof(idata.log) - strlen(idata.log) - 1);
  }
  strncat(idata.log,
          "\n<b>Done!</b> If any of the above were not found and it is certain "
          "you would need them (e.g. gtk4-layer-shell missing on wayland), "
          "please select \"Finish\", install them using your package manager "
          "of choice, and try again. Otherwise, press \"Next\" to proceed.\n",
          sizeof(idata.log) - strlen(idata.log) - 1);
  gtk_label_set_markup(GTK_LABEL(label), idata.log);
  if (fail) {
    gtk_button_set_label(GTK_BUTTON(nextb), "Finish");
    g_signal_handlers_disconnect_by_func(nextb, G_CALLBACK(stage_2), NULL);
    g_signal_connect(nextb, "clicked", G_CALLBACK(finish_callback), NULL);
  } else {
    g_signal_handlers_disconnect_by_func(nextb, G_CALLBACK(stage_2), NULL);
    g_signal_connect(nextb, "clicked", G_CALLBACK(stage_3), NULL);
  }
}
static void stage_1(gpointer user_data) {
  (void)user_data;
  GtkWidget *box = gtk_widget_get_first_child(vbox);
  GtkWidget *banner = gtk_widget_get_first_child(box);
  GtkWidget *sep = gtk_widget_get_next_sibling(banner);
  GtkWidget *label =
      gtk_widget_get_first_child(gtk_widget_get_next_sibling(sep));
  gtk_box_remove(GTK_BOX(box), banner);
  gtk_box_remove(GTK_BOX(box), sep);
  gtk_label_set_text(
      GTK_LABEL(label),
      "The wizard will first check for build dependencies. Please ensure that "
      "you have pkg-config and a compiler (tested: GCC, clang, netBSD cc) for "
      "the C "
      "language installed, as well as the below:\n - GTK4 development "
      "libraries (gtk4)\n - git\n - gtk4-layer-shell (for wayland)\n - X11 "
      "headers\n\nIf not, please select \"Cancel\" and install them now using "
      "your package manager of choice.");
  idata.step = 0;
  g_signal_handlers_disconnect_by_func(nextb, G_CALLBACK(stage_1), NULL);
  g_signal_connect(nextb, "clicked", G_CALLBACK(stage_2), NULL);
}

static void stage_0_cancel_on_alert_response(GObject *source_object,
                                             GAsyncResult *res,
                                             gpointer user_data) {
  GtkAlertDialog *dialog = GTK_ALERT_DIALOG(source_object);
  GtkWindow *parent_window = GTK_WINDOW(user_data);
  GError *error = NULL;

  int button_index = gtk_alert_dialog_choose_finish(dialog, res, &error);

  if (error != NULL) {
    g_error_free(error);
    return;
  }

  if (button_index == 1) {
    gtk_window_destroy(GTK_WINDOW(w));
  }
}

static void stage_0_cancel(gpointer user_data) {
  const char *buttons[] = {"Cancel", "Exit", NULL};

  GtkAlertDialog *dialog = gtk_alert_dialog_new("Are you sure?");
  gtk_alert_dialog_set_detail(dialog, "Doing so will exit the utility.");
  gtk_alert_dialog_set_buttons(dialog, buttons);
  gtk_alert_dialog_set_cancel_button(dialog, 0);
  gtk_alert_dialog_set_default_button(dialog, 0);

  gtk_alert_dialog_choose(dialog, GTK_WINDOW(w), NULL,
                          stage_0_cancel_on_alert_response, GTK_WINDOW(w));
  g_object_unref(dialog);
}

static void finish_callback(gpointer user_data) {
  gtk_window_destroy(GTK_WINDOW(w));
}

static void activate(GtkApplication *app, gpointer user_data) {
  w = gtk_application_window_new(app);
  gtk_window_set_title(GTK_WINDOW(w), "desktop-gremlin-linux Installer");
  gtk_window_set_default_size(GTK_WINDOW(w), 400, 300);
  vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
  gtk_widget_set_hexpand(vbox, TRUE);
  GtkWidget *box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
  gtk_widget_set_hexpand(box, TRUE);
  gtk_box_append(GTK_BOX(vbox), box);
  GtkWidget *picture = gtk_picture_new_for_resource(
      "/io/github/desktop-gremlin-linux/inst_banner.png");
  gtk_picture_set_content_fit(GTK_PICTURE(picture), GTK_CONTENT_FIT_FILL);
  gtk_widget_set_hexpand(picture, TRUE);
  gtk_widget_set_vexpand(picture, TRUE);

  GtkWidget *cap = gtk_scrolled_window_new();
  gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(cap), GTK_POLICY_EXTERNAL,
                                 GTK_POLICY_EXTERNAL);
  gtk_scrolled_window_set_propagate_natural_width(GTK_SCROLLED_WINDOW(cap),
                                                  FALSE);
  gtk_widget_set_size_request(cap, 140, 290);
  gtk_widget_set_hexpand(cap, FALSE);
  gtk_widget_set_vexpand(cap, TRUE);
  gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(cap), picture);

  gtk_box_append(GTK_BOX(box), cap);

  GtkWidget *sep = gtk_separator_new(GTK_ORIENTATION_VERTICAL);
  gtk_box_append(GTK_BOX(box), sep);
  GtkWidget *vbox2 = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
  gtk_widget_set_hexpand(vbox2, TRUE);
  gtk_box_append(GTK_BOX(box), vbox2);
  GtkWidget *label = gtk_label_new(
      "Welcome to the desktop-gremlin-linux Installer. This wizard will guide "
      "you through installing desktop-gremlin-linux on your PC.\n\nTo "
      "continue, press \"Next\"\n\nGitHub is the only place to get this free "
      "and open source software.\n\nRepository: "
      "https://github.com/potato-master369/desktop-gremlin-linux/\nThe default "
      "version checked out is  " DEGRLI_CHECKOUT_VERSION);
  gtk_label_set_wrap(GTK_LABEL(label), TRUE);
  gtk_widget_set_vexpand(label, TRUE);
  gtk_widget_set_hexpand(label, TRUE);
  gtk_label_set_xalign(GTK_LABEL(label), 0.0);
  gtk_label_set_yalign(GTK_LABEL(label), 0.0);
  gtk_widget_set_margin_start(label, 20);
  gtk_widget_set_margin_top(label, 30);
  gtk_box_append(GTK_BOX(vbox2), label);
  GtkWidget *sep2 = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
  gtk_box_append(GTK_BOX(vbox), sep2);
  GtkWidget *next = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
  nextb = gtk_button_new_with_label("Next >");
  gtk_box_append(GTK_BOX(next), nextb);
  cancelb = gtk_button_new_with_label("Cancel");
  gtk_box_append(GTK_BOX(next), cancelb);
  GtkWidget *viewbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
  gtk_widget_set_hexpand(viewbox, TRUE);
  gtk_widget_add_css_class(viewbox, "view");
  // gtk_widget_set_vexpand(viewbox, TRUE);
  gtk_widget_set_halign(next, GTK_ALIGN_END);
  gtk_widget_set_valign(next, GTK_ALIGN_END);
  gtk_widget_set_margin_end(next, 20);
  gtk_widget_set_margin_bottom(next, 20);
  gtk_widget_set_margin_top(next, 20);
  gtk_box_append(GTK_BOX(viewbox), next);
  gtk_box_append(GTK_BOX(vbox), viewbox);
  gtk_window_set_child(GTK_WINDOW(w), vbox);
  g_signal_connect(nextb, "clicked", G_CALLBACK(stage_1), NULL);
  g_signal_connect(cancelb, "clicked", G_CALLBACK(stage_0_cancel), NULL);
  // show w
  gtk_window_present(GTK_WINDOW(w));
}

int main(int argc, char **argv) {
  int ch;
  trace_log(INFO, " nf: started\n");
  while ((ch = getopt(argc, argv, "oc:l:")) != -1) {
    switch (ch) {
    case 'o':
      oflag = 1;
      break;
    case 'c':
      if (optarg)
        checkout_ver_o = optarg;
      else
        trace_log(WARN, "-c: expected argument!");
      break;
    case 'l':
      if (!optarg) {
        trace_log(WARN, "-l: expected argument!");
	break;
      }
      int x = atoi(optarg);
      trace_set_loglevel((char)x);
      break;
    case '?':
    default:
      usage();
      // NOTREACHED
    }
  }
  argc -= optind;
  argv += optind;
  set_cvr(checkout_ver_o);
  if (oflag) {
    GtkApplication *app =
        gtk_application_new("io.github.potato-master369.degrli-installer",
                            G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(old_activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
  } else {
    GtkApplication *app =
        gtk_application_new("io.github.potato-master369.degrli-installer",
                            G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
  }
  return 0;
}

static void usage(void) {
  fprintf(
      stderr,
      "desktop-gremlin-linux installer (degrli_installer)\n\n"
      "USAGE: degrli_installer [-o] [-c CHECKOUT] [-l LOGLEVEL]\n\n"
      "FLAGS\n"
      "\t-o: use old layout\n"
      "\t-c: checkout version CHECKOUT instead of normal version (git checkout)\n"
      "\t-l: set loglevel to LOGLEVEL\n");
  exit(1);
}

static gboolean update_ui_callback(gpointer user_data) {
  GtkWidget *label = gtk_widget_get_first_child(gtk_widget_get_first_child(
      gtk_widget_get_first_child(vbox))); // mild jank
  gtk_label_set_markup(GTK_LABEL(label), idata.log);
  if (idata.step == 4) {
    if (!idata.err)
      gtk_label_set_label(
          GTK_LABEL(label),
          "The installation process has been finished. You may now exit the "
          "wizard.\n\nThank you for using desktop-gremlin-linux!\n");
    gtk_button_set_label(GTK_BUTTON(nextb), "Finish");
    gtk_widget_set_sensitive(nextb, TRUE);
    g_signal_handlers_disconnect_by_func(nextb, G_CALLBACK(stage_3), NULL);
    g_signal_connect(nextb, "clicked", G_CALLBACK(finish_callback), NULL);
    return FALSE;
  }
  return FALSE;
}

static gpointer stage_3_thread(gpointer user_data) {
  (void)user_data;
  int result;
  strncat(idata.log, "Cloning the repository using git...\n",
          sizeof(idata.log) - strlen(idata.log) - 1);
  g_idle_add(update_ui_callback, NULL);
  result = clonegit();
  if (result != 0) {
    strncat(idata.log,
            "STOP: something went wrong while performing the above action.\n",
            sizeof(idata.log) - strlen(idata.log) - 1);
    idata.err = true;
    idata.step = 4;
    g_idle_add(update_ui_callback, NULL);
    return NULL;
  }
  g_usleep(100000);

  strncat(idata.log,
          "Changing directory and checking out to a stable version...\n",
          sizeof(idata.log) - strlen(idata.log) - 1);
  idata.step = 1;
  g_idle_add(update_ui_callback, NULL);
  result = cd_src();

  if (result != 0) {
    strncat(idata.log,
            "STOP: something went wrong while performing the above action.\n",
            sizeof(idata.log) - strlen(idata.log) - 1);
    idata.err = true;
    idata.step = 4;
    g_idle_add(update_ui_callback, NULL);
    return NULL;
  }
  g_usleep(100000);

  strncat(idata.log, "Building from source...\n",
          sizeof(idata.log) - strlen(idata.log) - 1);
  idata.step = 2;
  g_idle_add(update_ui_callback, NULL);
  result = build_src();

  if (result != 0) {
    strncat(idata.log,
            "STOP: something went wrong while performing the above action.\n",
            sizeof(idata.log) - strlen(idata.log) - 1);
    idata.err = true;
    idata.step = 4;
    g_idle_add(update_ui_callback, NULL);
    return NULL;
  }
  g_usleep(100000);

  strncat(idata.log, "Installing...\n",
          sizeof(idata.log) - strlen(idata.log) - 1);
  idata.step = 1;
  g_idle_add(update_ui_callback, NULL);
  result = install_src();

  if (result != 0) {
    strncat(idata.log,
            "STOP: something went wrong while performing the above action.\n",
            sizeof(idata.log) - strlen(idata.log) - 1);
    idata.err = true;
    idata.step = 4;
    g_idle_add(update_ui_callback, NULL);
    return NULL;
  }
  g_usleep(100000);

  strncat(idata.log, "Done! The software has been installed on your PC.\n",
          sizeof(idata.log) - strlen(idata.log) - 1);
  idata.step = 4;
  g_idle_add(update_ui_callback, NULL);
  return NULL;
}
