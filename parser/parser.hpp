#pragma once

#include <optional>
#include <string>
#include <models/contact.hpp>

std::optional<Contact> parseContact(std::string& s);