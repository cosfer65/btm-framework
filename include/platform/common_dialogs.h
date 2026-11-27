#pragma once

// #include "utils.h" // force link of library

/**
 * @brief Displays an open file dialog to the user.
 *
 * Presents a dialog box that allows the user to select a file from the file system.
 * The dialog filters files according to the specified file list.
 *
 * @param file_list A string specifying the file types to filter (e.g., "*.txt;*.png").
 * @return A pointer to a string containing the selected file path, or nullptr if no file was selected.
 */
const char* OpenFileDialog(const char* file_list);


/**
 * @brief Displays a standard Windows Save File dialog.
 *
 * Allows the user to choose an existing or new file path. The dialog
 * applies the file filters specified by @p file_list.
 *
 * @param file_list Windows common-dialog filter string containing display
 *                  names and patterns, separated and terminated by null characters.
 * @param def_ext The default file extension to use if the user does not specify one.
 * 
 * @return A pointer to the selected file path, or `nullptr` if the dialog is
 *         canceled or fails.
 */
const char* SaveFileDialog(const char* file_list, const char* def_ext="obj");
