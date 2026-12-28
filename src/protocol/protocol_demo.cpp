#include <iostream>

#include "protocol/message.hpp"
#include "protocol/message_serializer.hpp"
#include "protocol/frame_codec.hpp"

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <limits>
#include <windows.h>
#include <cassert>
#include <string>
#include <string_view>
#include <cstddef>



namespace tests
{
  int passed = 0;
  int failed = 0;

  // Проверяет, совпадает ли результат с ожидаемым.
  void check(bool condition, const std::string& testName)
  {
    if (condition)
    {
      ++passed;
      std::cout << "[PASS] " << testName << '\n';
    }
    else
    {
      ++failed;
      std::cout << "[FAIL] " << testName << '\n';
    }
  }

  // Проверяет, выбрасывает ли функция ожидаемое исключение.
  template <typename Exception, typename Function>
  void checkThrows(
    Function&& function,
    const std::string& testName)
  {
    try
    {
      function();

      check(false, testName + " (исключение не выброшено)");
    }
    catch (const Exception&)
    {
      check(true, testName);
    }
    catch (...)
    {
      check(false, testName + " (выброшено другое исключение)");
    }
  }

  // Сравнивает все поля двух сообщений.
  bool sameMessage(
    const protocol::Message& first,
    const protocol::Message& second)
  {
    return
      first.version == second.version &&
      first.message_id == second.message_id &&
      first.timestamp == second.timestamp &&
      first.type == second.type &&
      first.id_sender == second.id_sender &&
      first.id_recipient == second.id_recipient &&
      first.text == second.text;
  }

  // Превращает байтовый вектор в строку.
  // Это нужно, чтобы передать результат encodeFrame() в feed().
  std::string frameToString(const std::vector<std::uint8_t>& frame)
  {
    return std::string(
      frame.begin(),
      frame.end()
    );
  }

  // Создаёт четырёхбайтовый заголовок Big Endian.
  // Используется для проверки некорректных фреймов.
  std::string makeHeader(std::uint32_t size)
  {
    std::string header;

    header.push_back(static_cast<char>((size >> 24) & 0xFF));
    header.push_back(static_cast<char>((size >> 16) & 0xFF));
    header.push_back(static_cast<char>((size >> 8) & 0xFF));
    header.push_back(static_cast<char>(size & 0xFF));

    return header;
  }

  // Создаёт тестовое сообщение с заполненными полями.
  protocol::Message makeTestMessage()
  {
    protocol::Message message;

    message.version = 1;
    message.message_id = 123;
    message.timestamp = 123456789;
    message.type = "chat.message";
    message.id_sender = 1;
    message.id_recipient = 2;
    message.text = "Привет!";

    return message;
  }
}

// ============================================================
// 2. ТЕСТЫ MESSAGE
// ============================================================

void testMessage()
{
  using namespace tests;

  std::cout << "\n========== MESSAGE ==========\n";

  protocol::Message message;

  check(
    message.version == 1,
    "Значение version по умолчанию"
  );

  check(
    message.message_id == 0,
    "Значение message_id по умолчанию"
  );

  check(
    message.timestamp == 0,
    "Значение timestamp по умолчанию"
  );

  check(
    message.type == "chat.message",
    "Значение type по умолчанию"
  );

  check(
    message.id_sender == 0 &&
    message.id_recipient == 0 &&
    message.text.empty(),
    "Строковые поля по умолчанию пустые"
  );
}

// ============================================================
// 3. ТЕСТЫ MESSAGE SERIALIZER
// ============================================================

void testMessageSerializer()
{
  using namespace tests;

  std::cout << "\n========== MESSAGE SERIALIZER ==========\n";

  const protocol::Message original = makeTestMessage();

  // --------------------------------------------------------
  // ТЕСТ 1. Сериализация сообщения
  // --------------------------------------------------------

  const std::string json =
    protocol::serializeMessage(original);

  check(
    !json.empty(),
    "Сериализация возвращает непустую JSON-строку"
  );

  // --------------------------------------------------------
  // ТЕСТ 2. Десериализация сообщения
  // --------------------------------------------------------

  const protocol::Message restored =
    protocol::deserializeMessage(json);

  check(
    sameMessage(original, restored),
    "Десериализация восстанавливает все поля сообщения"
  );

  // --------------------------------------------------------
  // ТЕСТ 3. Повторный полный цикл
  // --------------------------------------------------------

  const std::string secondJson =
    protocol::serializeMessage(restored);

  const protocol::Message secondRestored =
    protocol::deserializeMessage(secondJson);

  check(
    sameMessage(original, secondRestored),
    "Повторная сериализация и десериализация"
  );

  // --------------------------------------------------------
  // ТЕСТ 4. Поддержка UTF-8
  // --------------------------------------------------------

  protocol::Message russianMessage = original;
  russianMessage.text = "Привет, мир!";

  const auto russianRestored =
    protocol::deserializeMessage(
      protocol::serializeMessage(russianMessage)
    );

  check(
    russianRestored.text == "Привет, мир!",
    "Сериализация и десериализация русского текста"
  );

  // --------------------------------------------------------
  // ТЕСТ 5. Большие значения чисел
  // --------------------------------------------------------

  protocol::Message maxMessage = original;

  maxMessage.message_id =
    std::numeric_limits<std::uint64_t>::max();

  maxMessage.timestamp =
    std::numeric_limits<std::uint64_t>::max();

  const auto maxRestored =
    protocol::deserializeMessage(
      protocol::serializeMessage(maxMessage)
    );

  check(
    maxRestored.message_id ==
    std::numeric_limits<std::uint64_t>::max() &&
    maxRestored.timestamp ==
    std::numeric_limits<std::uint64_t>::max(),
    "Обработка максимальных значений uint64_t"
  );

  // --------------------------------------------------------
  // ТЕСТ 6. Некорректный JSON
  // --------------------------------------------------------

  checkThrows<protocol::DeserializationError>(
    []()
    {
      protocol::deserializeMessage("{invalid json}");
    },
    "Отклонение некорректного JSON"
  );

  // --------------------------------------------------------
  // ТЕСТ 7. JSON является массивом, а не объектом
  // --------------------------------------------------------

  checkThrows<protocol::DeserializationError>(
    []()
    {
      protocol::deserializeMessage("[]");
    },
    "Отклонение JSON-массива"
  );

  // --------------------------------------------------------
  // ТЕСТ 8. Пустая JSON-строка
  // --------------------------------------------------------

  checkThrows<protocol::DeserializationError>(
    []()
    {
      protocol::deserializeMessage("");
    },
    "Отклонение пустой JSON-строки"
  );

  // --------------------------------------------------------
  // ТЕСТ 9. Отсутствует обязательное поле
  // --------------------------------------------------------

  checkThrows<protocol::DeserializationError>(
    []()
    {
      protocol::deserializeMessage(
        R"({
                    "version": 1,
                    "message_id": 1,
                    "timestamp": 1,
                    "type": "chat.message",
                    "recipient": "Alex",
                    "text": "Привет!"
                })"
      );
    },
    "Отклонение JSON без sender"
  );

  // --------------------------------------------------------
  // ТЕСТ 10. Неправильный тип поля
  // --------------------------------------------------------

  checkThrows<protocol::DeserializationError>(
    []()
    {
      protocol::deserializeMessage(
        R"({
                    "version": 1,
                    "message_id": 1,
                    "timestamp": 1,
                    "type": "chat.message",
                    "sender": 123,
                    "recipient": "Alex",
                    "text": "Привет!"
                })"
      );
    },
    "Отклонение числового sender"
  );

  // --------------------------------------------------------
  // ТЕСТ 11. Неподдерживаемая версия
  // --------------------------------------------------------

  checkThrows<protocol::DeserializationError>(
    []()
    {
      protocol::deserializeMessage(
        R"({
                    "version": 2,
                    "message_id": 1,
                    "timestamp": 1,
                    "type": "chat.message",
                    "sender": "Ruslan",
                    "recipient": "Alex",
                    "text": "Привет!"
                })"
      );
    },
    "Отклонение неподдерживаемой версии протокола"
  );

  // --------------------------------------------------------
  // ТЕСТ 12. Неподдерживаемый тип сообщения
  // --------------------------------------------------------

  checkThrows<protocol::DeserializationError>(
    []()
    {
      protocol::deserializeMessage(
        R"({
                    "version": 1,
                    "message_id": 1,
                    "timestamp": 1,
                    "type": "unknown.type",
                    "sender": "Ruslan",
                    "recipient": "Alex",
                    "text": "Привет!"
                })"
      );
    },
    "Отклонение неизвестного типа сообщения"
  );

  // --------------------------------------------------------
  // ТЕСТ 13. Пустой sender
  // --------------------------------------------------------

  checkThrows<protocol::DeserializationError>(
    []()
    {
      protocol::deserializeMessage(
        R"({
                    "version": 1,
                    "message_id": 1,
                    "timestamp": 1,
                    "type": "chat.message",
                    "sender": "",
                    "recipient": "Alex",
                    "text": "Привет!"
                })"
      );
    },
    "Отклонение пустого sender"
  );

  // --------------------------------------------------------
  // ТЕСТ 14. Пустой recipient
  // --------------------------------------------------------

  checkThrows<protocol::DeserializationError>(
    []()
    {
      protocol::deserializeMessage(
        R"({
                    "version": 1,
                    "message_id": 1,
                    "timestamp": 1,
                    "type": "chat.message",
                    "sender": "Ruslan",
                    "recipient": "",
                    "text": "Привет!"
                })"
      );
    },
    "Отклонение пустого recipient"
  );

  // --------------------------------------------------------
  // ТЕСТ 15. Пустой текст
  // --------------------------------------------------------

  checkThrows<protocol::DeserializationError>(
    []()
    {
      protocol::deserializeMessage(
        R"({
                    "version": 1,
                    "message_id": 1,
                    "timestamp": 1,
                    "type": "chat.message",
                    "sender": "Ruslan",
                    "recipient": "Alex",
                    "text": ""
                })"
      );
    },
    "Отклонение пустого текста"
  );

  // --------------------------------------------------------
  // ТЕСТ 16. Отрицательное беззнаковое число
  // --------------------------------------------------------

  checkThrows<protocol::DeserializationError>(
    []()
    {
      protocol::deserializeMessage(
        R"({
                    "version": -1,
                    "message_id": 1,
                    "timestamp": 1,
                    "type": "chat.message",
                    "sender": "Ruslan",
                    "recipient": "Alex",
                    "text": "Привет!"
                })"
      );
    },
    "Отклонение отрицательного version"
  );

  // --------------------------------------------------------
  // ТЕСТ 17. Число с плавающей точкой вместо целого
  // --------------------------------------------------------

  checkThrows<protocol::DeserializationError>(
    []()
    {
      protocol::deserializeMessage(
        R"({
                    "version": 1,
                    "message_id": 1,
                    "timestamp": 1.5,
                    "type": "chat.message",
                    "sender": "Ruslan",
                    "recipient": "Alex",
                    "text": "Привет!"
                })"
      );
    },
    "Отклонение дробного timestamp"
  );

  // --------------------------------------------------------
  // ТЕСТ 18. Переполнение uint32_t
  // --------------------------------------------------------

  checkThrows<protocol::DeserializationError>(
    []()
    {
      protocol::deserializeMessage(
        R"({
                    "version": 4294967296,
                    "message_id": 1,
                    "timestamp": 1,
                    "type": "chat.message",
                    "sender": "Ruslan",
                    "recipient": "Alex",
                    "text": "Привет!"
                })"
      );
    },
    "Отклонение переполнения version"
  );

  // --------------------------------------------------------
  // ТЕСТ 19. Переполнение uint64_t
  // --------------------------------------------------------

  checkThrows<protocol::DeserializationError>(
    []()
    {
      protocol::deserializeMessage(
        R"({
                    "version": 1,
                    "message_id": 18446744073709551616,
                    "timestamp": 1,
                    "type": "chat.message",
                    "sender": "Ruslan",
                    "recipient": "Alex",
                    "text": "Привет!"
                })"
      );
    },
    "Отклонение переполнения message_id"
  );

  // --------------------------------------------------------
  // ТЕСТ 20. Слишком большой JSON
  // --------------------------------------------------------

  checkThrows<protocol::DeserializationError>(
    []()
    {
      const std::string hugeJson(1024 * 1024 + 1, 'a');

      protocol::deserializeMessage(hugeJson);
    },
    "Отклонение JSON размером больше 1 MiB"
  );
}

// ============================================================
// 4. ТЕСТЫ FRAME CODEC
// ============================================================

void testFrameCodec()
{
  using namespace tests;

  std::cout << "\n========== FRAME CODEC ==========\n";

  // --------------------------------------------------------
  // ТЕСТ 21. Упаковка обычного сообщения
  // --------------------------------------------------------

  const std::string payload = "Hello";

  const auto frame = protocol::encodeFrame(payload);

  check(
    frame.size() == 9,
    "Фрейм содержит 4 байта заголовка и 5 байт данных"
  );

  // --------------------------------------------------------
  // ТЕСТ 22. Проверка Big Endian
  // --------------------------------------------------------

  check(
    frame[0] == 0x00 &&
    frame[1] == 0x00 &&
    frame[2] == 0x00 &&
    frame[3] == 0x05,
    "Заголовок записан в формате Big Endian"
  );

  // --------------------------------------------------------
  // ТЕСТ 23. Данные не изменились после упаковки
  // --------------------------------------------------------

  const std::string decodedPayload(
    frame.begin() + 4,
    frame.end()
  );

  check(
    decodedPayload == payload,
    "Полезная нагрузка сохранилась после упаковки"
  );

  // --------------------------------------------------------
  // ТЕСТ 24. Поддержка UTF-8
  // --------------------------------------------------------

  const std::string russianPayload = "Привет!";

  const auto russianFrame =
    protocol::encodeFrame(russianPayload);

  check(
    russianFrame.size() == 4 + russianPayload.size(),
    "Размер UTF-8 фрейма считается в байтах"
  );

  // --------------------------------------------------------
  // ТЕСТ 25. Пустая полезная нагрузка
  // --------------------------------------------------------

  checkThrows<protocol::FrameError>(
    []()
    {
      protocol::encodeFrame("");
    },
    "Отклонение пустой полезной нагрузки"
  );

  // --------------------------------------------------------
  // ТЕСТ 26. Слишком большая полезная нагрузка
  // --------------------------------------------------------

  checkThrows<protocol::FrameError>(
    []()
    {
      const std::string hugePayload(
        static_cast<std::size_t>(
          protocol::MAX_FRAME_SIZE
          ) + 1,
        'a'
      );

      protocol::encodeFrame(hugePayload);
    },
    "Отклонение полезной нагрузки больше 1 MiB"
  );

  // --------------------------------------------------------
  // ТЕСТ 27. Максимально допустимый размер
  // --------------------------------------------------------

  const std::string maxPayload(
    protocol::MAX_FRAME_SIZE,
    'a'
  );

  const auto maxFrame =
    protocol::encodeFrame(maxPayload);

  check(
    maxFrame.size() ==
    static_cast<std::size_t>(
      protocol::MAX_FRAME_SIZE
      ) + 4,
    "Принимается полезная нагрузка размером ровно 1 MiB"
  );

  // --------------------------------------------------------
  // ТЕСТ 28. Декодирование целого фрейма
  // --------------------------------------------------------

  protocol::FrameDecoder decoder;

  const auto decodedFrames =
    decoder.feed(frameToString(frame));

  check(
    decodedFrames.size() == 1 &&
    decodedFrames[0] == "Hello",
    "Декодирование целого фрейма"
  );

  // --------------------------------------------------------
  // ТЕСТ 29. Декодирование UTF-8
  // --------------------------------------------------------

  protocol::FrameDecoder russianDecoder;

  const auto decodedRussian =
    russianDecoder.feed(frameToString(russianFrame));

  check(
    decodedRussian.size() == 1 &&
    decodedRussian[0] == russianPayload,
    "Декодирование UTF-8 сообщения"
  );

  // --------------------------------------------------------
  // ТЕСТ 30. Частичный заголовок
  // --------------------------------------------------------

  protocol::FrameDecoder partialHeaderDecoder;

  const std::string partialHeader = "\x00\x00";

  const auto firstPart =
    partialHeaderDecoder.feed(partialHeader);

  check(
    firstPart.empty(),
    "Частичный заголовок не вызывает ошибку"
  );

  // --------------------------------------------------------
  // ТЕСТ 31. Заголовок пришёл полностью, данных мало
  // --------------------------------------------------------

  protocol::FrameDecoder partialPayloadDecoder;

  const std::string partialFrame =
    makeHeader(5) + "He";

  const auto partialResult =
    partialPayloadDecoder.feed(partialFrame);

  check(
    partialResult.empty(),
    "Неполная полезная нагрузка ожидает продолжения"
  );

  // --------------------------------------------------------
  // ТЕСТ 32. Продолжение ранее полученного фрейма
  // --------------------------------------------------------

  const auto remainingResult =
    partialPayloadDecoder.feed("llo");

  check(
    remainingResult.size() == 1 &&
    remainingResult[0] == "Hello",
    "Фрейм успешно собирается из двух частей"
  );

  // --------------------------------------------------------
  // ТЕСТ 33. Получение по одному байту
  // --------------------------------------------------------

  protocol::FrameDecoder byteDecoder;

  const std::string completeFrame =
    frameToString(frame);

  std::vector<std::string> byteResults;

  for (char byte : completeFrame)
  {
    const auto result =
      byteDecoder.feed(std::string_view(&byte, 1));

    byteResults.insert(
      byteResults.end(),
      result.begin(),
      result.end()
    );
  }

  check(
    byteResults.size() == 1 &&
    byteResults[0] == "Hello",
    "Фрейм собирается при поступлении по одному байту"
  );

  // --------------------------------------------------------
  // ТЕСТ 34. Два фрейма одновременно
  // --------------------------------------------------------

  protocol::FrameDecoder multipleDecoder;

  const auto frameOne = protocol::encodeFrame("First");
  const auto frameTwo = protocol::encodeFrame("Second");

  const std::string twoFrames =
    frameToString(frameOne) +
    frameToString(frameTwo);

  const auto multipleResult =
    multipleDecoder.feed(twoFrames);

  check(
    multipleResult.size() == 2 &&
    multipleResult[0] == "First" &&
    multipleResult[1] == "Second",
    "Декодирование двух фреймов за один вызов"
  );

  // --------------------------------------------------------
  // ТЕСТ 35. Второй фрейм пришёл не полностью
  // --------------------------------------------------------

  protocol::FrameDecoder secondPartialDecoder;

  const std::string firstAndPartialSecond =
    frameToString(frameOne) +
    makeHeader(6) +
    "Sec";

  const auto firstAndPartialResult =
    secondPartialDecoder.feed(firstAndPartialSecond);

  check(
    firstAndPartialResult.size() == 1 &&
    firstAndPartialResult[0] == "First",
    "Полный первый фрейм извлекается, второй ожидает данные"
  );

  const auto secondRemainingResult =
    secondPartialDecoder.feed("ond");

  check(
    secondRemainingResult.size() == 1 &&
    secondRemainingResult[0] == "Second",
    "Второй фрейм завершается после получения остатка"
  );

  // --------------------------------------------------------
  // ТЕСТ 36. Пустой feed не удаляет накопленные данные
  // --------------------------------------------------------

  protocol::FrameDecoder emptyFeedDecoder;

  emptyFeedDecoder.feed(makeHeader(5) + "He");

  const auto emptyFeedResult =
    emptyFeedDecoder.feed("");

  const auto afterEmptyFeed =
    emptyFeedDecoder.feed("llo");

  check(
    emptyFeedResult.empty() &&
    afterEmptyFeed.size() == 1 &&
    afterEmptyFeed[0] == "Hello",
    "Пустой feed не сбрасывает накопленные байты"
  );

  // --------------------------------------------------------
  // ТЕСТ 37. Нулевой размер фрейма
  // --------------------------------------------------------

  checkThrows<protocol::FrameError>(
    []()
    {
      protocol::FrameDecoder decoder;
      decoder.feed(makeHeader(0));
    },
    "Отклонение фрейма с нулевым размером"
  );

  // --------------------------------------------------------
  // ТЕСТ 38. Размер больше максимального
  // --------------------------------------------------------

  checkThrows<protocol::FrameError>(
    []()
    {
      protocol::FrameDecoder decoder;

      decoder.feed(
        makeHeader(protocol::MAX_FRAME_SIZE + 1)
      );
    },
    "Отклонение фрейма больше 1 MiB"
  );

  // --------------------------------------------------------
  // ТЕСТ 39. Reset удаляет накопленные данные
  // --------------------------------------------------------

  protocol::FrameDecoder resetDecoder;

  resetDecoder.feed(makeHeader(5) + "He");

  resetDecoder.reset();

  const auto afterReset =
    resetDecoder.feed(frameToString(frame));

  check(
    afterReset.size() == 1 &&
    afterReset[0] == "Hello",
    "Reset очищает буфер декодера"
  );
}

// ============================================================
// 5. ИНТЕГРАЦИОННЫЕ ТЕСТЫ
// ============================================================

void testIntegration()
{
  using namespace tests;

  std::cout << "\n========== INTEGRATION ==========\n";

  // --------------------------------------------------------
  // ТЕСТ 40. Полный цикл Message -> JSON -> Frame -> Message
  // --------------------------------------------------------

  const protocol::Message original = makeTestMessage();

  // 1. Message -> JSON
  const std::string json =
    protocol::serializeMessage(original);

  // 2. JSON -> Frame
  const auto frame =
    protocol::encodeFrame(json);

  // 3. Frame -> JSON
  protocol::FrameDecoder decoder;

  const auto decodedJson =
    decoder.feed(frameToString(frame));

  // 4. JSON -> Message
  bool successful = false;

  if (decodedJson.size() == 1)
  {
    const auto restored =
      protocol::deserializeMessage(decodedJson[0]);

    successful = sameMessage(original, restored);
  }

  check(
    successful,
    "Полный цикл Message -> JSON -> Frame -> Message"
  );

  // --------------------------------------------------------
  // ТЕСТ 41. Полный цикл с фрагментированной передачей
  // --------------------------------------------------------

  const auto fragmentedFrame =
    protocol::encodeFrame(
      protocol::serializeMessage(original)
    );

  const std::string fragmentedData =
    frameToString(fragmentedFrame);

  protocol::FrameDecoder fragmentedDecoder;

  std::vector<std::string> received;

  // Передаём данные небольшими частями по 3 байта.
  for (std::size_t i = 0; i < fragmentedData.size(); i += 3)
  {
    const std::string_view part(
      fragmentedData.data() + i,
      std::min<std::size_t>(
        3,
        fragmentedData.size() - i
      )
    );

    const auto result = fragmentedDecoder.feed(part);

    received.insert(
      received.end(),
      result.begin(),
      result.end()
    );
  }

  bool fragmentedSuccessful = false;

  if (received.size() == 1)
  {
    const auto restored =
      protocol::deserializeMessage(received[0]);

    fragmentedSuccessful =
      sameMessage(original, restored);
  }

  check(
    fragmentedSuccessful,
    "Полный цикл при передаче фрейма частями"
  );
}

// ============================================================
// 6. ТОЧКА ВХОДА
// ============================================================

int main()
{
  SetConsoleCP(CP_UTF8);
  SetConsoleOutputCP(CP_UTF8);
  
  using namespace tests;

  std::cout << "========================================\n";
  std::cout << "       MESSENGER PROTOCOL TESTS\n";
  std::cout << "========================================\n";

  testMessage();
  testMessageSerializer();
  testFrameCodec();
  testIntegration();

  std::cout << "\n========================================\n";
  std::cout << "              TEST RESULTS\n";
  std::cout << "========================================\n";

  std::cout << "Всего тестов: " << passed + failed << '\n';
  std::cout << "Пройдено:     " << passed << '\n';
  std::cout << "Провалено:    " << failed << '\n';

  std::cout << "========================================\n";

  if (failed == 0)
  {
    std::cout << "Все тесты успешно пройдены!\n";
    return 0;
  }

  std::cout << "Некоторые тесты завершились ошибкой!\n";
  return 1;
}