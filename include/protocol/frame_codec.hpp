#pragma once

#include <cstdint>
#include <stdexcept>
#include <vector>
#include <string_view>


namespace protocol {
	inline constexpr std::size_t FRAME_HEADER_SIZE = sizeof(std::uint32_t);
	inline constexpr std::uint32_t MAX_FRAME_SIZE  = 1024 * 1024;


	/**
	 * @brief Исключение, выбрасываемое при ошибках кодирования или декодирования кадра.
	 * 
	 * Возникает, если кадр превышает максильно допустимый размер (@ref MAX_FRAME_SIZE)
	 * или размер кадра равен 0.
	 */
	class FrameError : public std::runtime_error {
	public:
		using std::runtime_error::runtime_error;
	};

	
	class FrameDecoder {
	public:
		/**
	   * @brief Добавляет байты и извлекает готовые кадры.
	   *
	   * Полученные данные добавляются во внутренний буфер.
	   * Неполные кадры сохраняются до следующего вызова
	   * Один вызов может вернуть несколько готовых сообщений.
	   *
	   * @param[in] bytes Порция принятых байтов.
	   *
	   * @return Список полностью собранных сообщений.
	   *         Если ни одного собранного полного кадра
	   *         нет, то возвращается пустой массив
	   *
	   * @throws FrameError Если обнаружен некорректный заголовок или недопустимый размер кадра.
	   *
	   * @note Каждый экземпляр FrameDecoder обслуживает только одно TCP-соединение
	   *
	   * @warning После FrameError нельзя продолжать обработку
		 *          того же поврежденного TCP-потока.
	   */
		std::vector<std::string> feed(std::string_view bytes);

		/**
		 * @brief Очищает внутренний буфер FrameDecoder.
		 * 
		 * Удаляет все накопленные байты, включая незавершенные заголовки и сообщения.
		 * 
		 * @warning Вызов метода не восстанавливает поврежденный TCP-поток.
		 *          После FrameError соединение следует закрыть.
		 */
		void reset() noexcept;

	private:
		std::vector<std::uint8_t> buffer_;
	};


	/**
	 * @brief Кодирует полезную нагрузку в сетевой кадр с заголовком длины.
	 * 
	 * Формирует кадр, добавляя перед переданными данными 4-байтовый заголовок
	 * (@ref FRAME_HEADER_SIZE) с размером полезной нагрузки.
	 * 
	 * @param[in] payload Исходные данные, которые упаковываются в кадр.
	 * 
	 * @return Массив байтов, готовый к отправке по сети; содержит в начале 
	 *         заголовок - за ним идет полезная нагрузка, 
	 * 
	 * @throws FrameError Если размер @p payload превышает @ref MAX_FRAME_SIZE
	 *         или размер равен 0.
	 */
	std::vector<std::uint8_t> encodeFrame(std::string_view payload);
}