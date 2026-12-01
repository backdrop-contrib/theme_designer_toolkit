<?php
/**
 * @file
 * Administration pages for Theme Designer Toolkit.
 */

/**
 * Page callback for the tools and base themes tabs.
 */
function theme_designer_toolkit_admin_page($section = 'tools') {
  $build = array();
  $is_themes = $section === 'themes';
  $section = $is_themes ? 'themes' : 'tools';
  $registry = theme_designer_toolkit_get_registry();

  if ($is_themes) {
    $intro = t('Discover base themes for building custom Backdrop CMS themes and subthemes.');
    $install_path = 'admin/appearance/install';
    $install_label = t('Install new themes');
    $projects = list_themes();
  }
  else {
    $intro = t('Discover and access tools that simplify theme design and development in Backdrop CMS.');
    $install_path = 'admin/modules/install';
    $install_label = t('Install new modules');
    $projects = system_rebuild_module_data();
  }

  if (theme_designer_toolkit_path_access($install_path)) {
    $intro .= ' ' . l($install_label, $install_path) . '.';
  }
  $build['intro'] = array(
    '#markup' => '<p>' . $intro . '</p>',
  );

  $header = array(
    $is_themes ? t('Base theme') : t('Tool'),
    t('Description'),
    t('Status'),
    t('Operations'),
  );
  $rows = array();

  foreach ($registry[$section] as $name => $project) {
    $is_library = !$is_themes && isset($project['type']) && $project['type'] === 'library';
    $installed = !$is_library && isset($projects[$name]);
    $enabled = $installed && !empty($projects[$name]->status);

    if ($is_library) {
      $status = t('Not applicable');
    }
    elseif ($enabled) {
      $status = t('Enabled');
    }
    elseif ($installed) {
      $status = t('Disabled');
    }
    else {
      $status = t('Not installed');
    }

    $operations = array();
    if (!$is_themes && $enabled && !empty($project['path']) &&
        theme_designer_toolkit_path_access($project['path'])) {
      $operations[] = l(t('Open tool'), $project['path']);
    }
    $operations[] = l(t('Project page'), $project['project']);

    $rows[] = array(
      check_plain($project['name']),
      check_plain($project['description']),
      $status,
      implode(' | ', $operations),
    );
  }

  $build['projects'] = array(
    '#theme' => 'table',
    '#header' => $header,
    '#rows' => $rows,
    '#empty' => $is_themes ? t('No base themes are available.') : t('No tools are available.'),
  );

  $build['update'] = backdrop_get_form('theme_designer_toolkit_update_form', $section);
  $build['disclaimer'] = array(
    '#markup' => '<p>' . t('Theme Designer Toolkit is intended for project discovery, not endorsement. Each listed project is independently maintained by its respective maintainers. Users should review the project documentation, compatibility, and maintenance status before use.') . '</p>',
  );

  return $build;
}

/**
 * Checks whether an internal path is available to the current user.
 */
function theme_designer_toolkit_path_access($path) {
  $item = menu_get_item($path);
  return !empty($item['access']) && !empty($item['path']) && $item['path'] === $path;
}

/**
 * Form for updating both lists in a single request.
 */
function theme_designer_toolkit_update_form($form, &$form_state, $section = 'tools') {
  $form['section'] = array(
    '#type' => 'value',
    '#value' => $section === 'themes' ? 'themes' : 'tools',
  );
  $form['actions'] = array(
    '#type' => 'actions',
  );
  $form['actions']['submit'] = array(
    '#type' => 'submit',
    '#value' => t('Update lists'),
  );
  return $form;
}

/**
 * Submit handler for the registry update form.
 */
function theme_designer_toolkit_update_form_submit($form, &$form_state) {
  if (theme_designer_toolkit_update_tools()) {
    backdrop_set_message(t('Tools and base themes lists updated successfully.'));
  }
  else {
    backdrop_set_message(t('Unable to update the tools and base themes lists.'), 'error');
  }

  $form_state['redirect'] = $form_state['values']['section'] === 'themes' ?
    'admin/appearance/toolkit/themes' : 'admin/appearance/toolkit';
}
