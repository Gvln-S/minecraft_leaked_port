#include "stdafx.h"
#include "Language.h"

Language* Language::singleton = new Language();

Language::Language()
{
}

Language* Language::getInstance()
{
	return singleton;
}

// Ignoramos el va_start para evitar el error estricto C2338 en Windows
wstring Language::getElement(const wstring& elementId, ...)
{
	return elementId;
}

wstring Language::getElement(const wstring& elementId, va_list args)
{
	return elementId;
}

wstring Language::getElementName(const wstring& elementId)
{
	return elementId;
}

wstring Language::getElementDescription(const wstring& elementId)
{
	return elementId;
}