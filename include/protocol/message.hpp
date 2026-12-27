#pragma once
#include <string>
#include <cstdint>


namespace protocol
{

	/**
	 * @brief Представляет сообщение мессенджера.
	 * 
	 * Содержит информацию об отправителе, получателе, 
	 * метаданные, содержимое сообщения.
	 */
	struct Message
	{
		/// Версия формата сообщения
		std::uint32_t version{ 1 };

		std::uint64_t message_id{ 0 };

		/// Время создания сообщения в формате Unix Timestamp (В секундах).
		std::uint64_t timestamp{ 0 };

		std::uint64_t id_sender;
		std::uint64_t id_recipient;
		std::string   type{ "chat.message" };
		std::string   text;
	};
}