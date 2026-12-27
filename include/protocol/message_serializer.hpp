#pragma once

#include <string>
#include <stdexcept>

#include "message.hpp"

namespace protocol 
{
	/**
	 * @brief
	 * 
	 * @param[in] message Сообщение, которое необходимо сериализовать.
	 * 
	 * @return Строка, содержащее JSON-представление сообщения.
	 */
	std::string serializeMessage(const Message& message);

	/**
	 * @brief Исключение, возникающее при ошибке десериализации сообщения.
	 * 
	 * Используется, если JSON некоректен, содержит неподходящие
	 * поля или не соответствует поддерживаемой версии, типу сообщения
	 * или размер больше разрешенного максимального.
	 */
	class DeserializationError : public std::runtime_error
	{
	public:
		explicit DeserializationError(const std::string& message) : std::runtime_error(message)
		{

		}
	};

	/**
	 * @brief Преобразует JSON-строку в объект Message
	 * 
	 * Проверяет корректность JSON, наличие необходимых полей
	 * и соответствие данных требованиям протокола.
	 * 
	 * @param[in] jsonText JSON-строка с данными сообщения.
	 * 
	 * @return Десериализованный объект Message.
	 * 
	 * @throws DesirializationError Если JSON некоректен
	 *         или данные не проходят проверку.
	 */
	Message deserializeMessage(const std::string& jsonText);
}