# Лабораторная работа №2. Компания по сбыту лекарственных препаратов

Объектная модель оптовой фармацевтической компании: каталог, партии и их качество, склад, клиенты, заказы, счета, доставка, сотрудники. Язык C++20, сборка CMake, тесты GoogleTest. Библиотека домена ничего не печатает и не читает с консоли, меню отделено от неё.

## Сборка и запуск

Нужны CMake 3.28 или новее, Ninja и GCC 16 или свежий Clang (проверено на 22). GCC 14 не подойдёт: он падает на модулях C++20 с внутренней ошибкой, подробности в [ADR-0002](docs/adr/0002-modules.md). Для отчёта о покрытии ещё gcovr (GCC) или llvm-profdata и llvm-cov (Clang). GoogleTest скачивается при первой настройке.

Все команды выполняются из папки `lab2`.

```bash
cmake --workflow --preset debug       # настроить, собрать, прогнать тесты
./build/default/bin/Debug/main        # запустить меню
```

| Пресет | Что делает |
|---|---|
| `debug` | сборка с отладочной информацией и тесты |
| `release` | оптимизированная сборка и тесты |
| `asan` | тесты под AddressSanitizer и UndefinedBehaviorSanitizer |
| `coverage` | тесты и отчёт о покрытии, порог 90% строк в каждом файле |
| `asan-coverage` | оба последних подряд |

Документация по классам собирается Doxygen и открывается из `build/docs/html/index.html`:

```bash
cmake --preset default
cmake --build --preset docs
```

```bash
cmake --workflow --preset coverage                 # таблица покрытия в конце вывода
ctest --preset debug -R WarehouseReserve           # часть тестов по имени
CC=clang CXX=clang++ cmake --workflow --preset debug   # собрать clang, папку build перед этим удалить
```

## Структура

```
src/lib/<папка>/         домен: X.cppm это интерфейс класса, X.cpp его реализация
cli/                     меню, демонстрационные данные, main
tests/<папка>_tests/     тесты, файл теста повторяет имя файла кода
tests/helpers/           готовые объекты для тестов
cmake/                   предупреждения, конфигурации, покрытие
```

Код написан на модулях C++20: один класс, один модуль. Класс `Order` из папки `sales` лежит в модуле `lab2.sales.Order`, и подключают его строкой `import lab2.sales.Order;`.

Зависимости между папками идут в одну сторону, циклов нет. Запись `A <- B` значит «B использует A»:

```
errors <- common <- catalog <- quality <- clients <- staff <- warehouse <- sales
common <- finance
staff, warehouse <- delivery
все папки <- company <- cli
```

## Меню

При запуске уже есть препараты, партии, клиенты, сотрудники и машины. Сроки отсчитываются от сегодняшней даты, дату можно перевести вперёд пунктом 28.

Короткий показательный сценарий, по одному ответу в строке:

```
8  -> APT -> PARA -> 250 -> 0      оформить заказ аптеке, со склада отложатся две партии
4                                  склад: первой зарезервирована партия, которая раньше истекает
11 -> ЗК-1 -> K-1 -> V-1 -> 15     отгрузить, выставляется счёт
12 -> ЗК-1                         подтвердить доставку
13 -> ЗК-1 -> 717 -> 50 -> 0       оплатить, заказ закрывается
15 -> ЗК-1 -> PARA -> 10 -> 2      вернуть лишнее
17 -> PARA-OLD -> брак -> 2        отозвать партию, видно, сколько собрать у клиентов
25                                 начислить зарплату
7                                  отчёт
```

Ошибочный ввод меню переспрашивает, а нарушение правил показывает строкой «Отказ: ...» и работает дальше.

## Правила домена

- **FEFO.** Заказ набирается с партии, у которой раньше истекает срок годности (`Warehouse::reserve`).
- **Качество.** Новая партия на карантине, пока её не подтвердит сертификат. Просроченная и отозванная партия не резервируется и не отгружается (`Batch::ensure_sellable`).
- **Хранение.** Холодовой препарат принимает только холодная зона и везёт только рефрижератор с подходящей температурой. Препарат строгого учёта хранится в сейфе, выдаёт его кладовщик с допуском, везёт фургон с сейфом.
- **Лицензии.** Рецептурный препарат и препарат строгого учёта продаются только клиенту с действующей лицензией своего вида. Строгий учёт ещё ограничен по количеству в заказе и не подлежит возврату.
- **Договор и кредит.** Подтвердить заказ можно при действующем договоре и если сумма помещается в кредитный лимит. Оплата возвращает лимит.
- **Скидки.** Не складываются, действует самая выгодная для клиента.
- **Статусы заказа.** Черновик, подтверждён, отгружен, доставлен, закрыт. Отменить можно до отгрузки. Закрывается заказ, когда он и доставлен, и оплачен.
- **Отзыв партии.** Партия снимается с продажи, заказы, под которые она отложена, отменяются, а по отгрузкам считается, сколько упаковок собрать у клиентов.
- **Возврат.** Только по закрытому заказу, в течение 14 дней после доставки, брак принимается и позже.

Упрощения: одна отгрузка на заказ одной машиной, НДС с возвратов не пересчитывается, данные живут в памяти до выхода из программы.

## Классы

Как считается, написано в разделе «Статистика». «Методы» это публичные методы с поведением вместе с переопределёнными, без геттеров, конструкторов и операторов.

| Класс | Поля | Методы | Ассоциации (связанные классы) |
|---|---|---|---|
| Accounting | 10 | 11 | BankAccount, Date, DocumentNumerator, Invoice, Money, Refund, TaxCalculator |
| ActiveSubstance | 2 | 2 | нет |
| Address | 4 | 2 | нет |
| BankAccount | 3 | 5 | Money |
| Batch | 5 | 5 | Date, DatePeriod, Drug, Money, QualityCertificate |
| BatchRecall | 6 | 6 | Date, Quantity |
| Client | 7 | 11 | Address, ContactInfo, Contract, CreditLimit, Date, Drug, License, Money |
| ClientRegistry | 1 | 5 | Client, Date |
| ColdZone | 1 | 3 | Quantity |
| CompanyReport | 11 | 3 | Accounting, Date, Money, OrderDesk, Warehouse |
| ContactInfo | 3 | 2 | нет |
| Contract | 4 | 4 | Date, DatePeriod |
| ContractDiscount | 1 | 1 | Date, Order, OrderItem |
| ControlledDrug | 2 | 6 | ActiveSubstance, DosageForm, Manufacturer, Quantity |
| CreditLimit | 2 | 4 | Money |
| Date | 1 | 3 | нет |
| DatePeriod | 2 | 3 | Date |
| DeliveryService | 3 | 7 | Date, DocumentNumerator, Driver, Drug, Quantity, Reservation, Route, Shipment, Vehicle |
| Discount | 1 | 1 | Date, Order, OrderItem |
| DocumentNumerator | 2 | 1 | нет |
| DosageForm | 4 | 3 | нет |
| Driver | 3 | 7 | Date, Money |
| Drug | 5 | 8 | ActiveSubstance, DosageForm, Manufacturer |
| DrugCatalog | 1 | 5 | Drug |
| Employee | 4 | 7 | Date, Money |
| HospitalClient | 2 | 3 | Address, ContactInfo, Money |
| InventoryCheck | 3 | 3 | Date, Quantity, Warehouse |
| Invoice | 6 | 6 | Date, Money, Payment |
| License | 4 | 4 | Date, DatePeriod |
| Manager | 3 | 6 | Client, Date, Money |
| Manufacturer | 4 | 3 | ContactInfo, Date |
| Money | 1 | 5 | нет |
| Order | 6 | 16 | Client, Date, Drug, Money, OrderItem, Quantity |
| OrderDesk | 4 | 9 | Client, Date, Discount, DocumentNumerator, Drug, Money, Order, OrderItem, PriceList, Quantity, Warehouse |
| OrderItem | 5 | 6 | Drug, Money, Quantity |
| OverTheCounterDrug | 1 | 4 | ActiveSubstance, DosageForm, Manufacturer |
| Payment | 4 | 2 | Date, Money |
| Payroll | 3 | 4 | Employee, Money |
| PharmaCompany | 11 | 27 | Accounting, Batch, BatchRecall, Client, ClientRegistry, Date, DeliveryService, Discount, DocumentNumerator, Driver, Drug, DrugCatalog, InventoryCheck, Manager, Money, Order, OrderDesk, Payroll, PriceList, QualityCertificate, Quantity, StaffRegistry, Storekeeper, Vehicle, Warehouse |
| PharmacyClient | 1 | 5 | Address |
| PrescriptionDrug | 2 | 5 | ActiveSubstance, Date, DosageForm, Manufacturer, Quantity |
| PriceList | 2 | 4 | Drug, Money |
| ProductReturn | 6 | 3 | Date, Order, Quantity |
| QualityCertificate | 4 | 1 | Date |
| Quantity | 1 | 2 | нет |
| RefrigeratedTruck | 2 | 5 | Drug, Quantity |
| Refund | 4 | 1 | BankAccount, Date, Money |
| Reservation | 3 | 2 | Quantity |
| RoomZone | 2 | 3 | Quantity |
| Route | 4 | 4 | Address |
| SafeZone | 1 | 2 | Quantity, Storekeeper |
| Shipment | 7 | 4 | Date, Driver, Reservation, Route, Vehicle |
| StaffRegistry | 3 | 7 | Client, Driver, Manager, Storekeeper |
| StockItem | 3 | 7 | Batch, Quantity |
| StorageZone | 4 | 11 | Batch, Date, Quantity, StockItem, Storekeeper, TemperatureLog |
| Storekeeper | 2 | 6 | нет |
| TaxCalculator | 2 | 2 | Money |
| TemperatureLog | 3 | 5 | нет |
| Van | 1 | 2 | Drug, Quantity |
| Vehicle | 4 | 9 | Drug, Quantity, Route |
| VolumeDiscount | 2 | 1 | Date, Order, OrderItem, Quantity |
| Warehouse | 4 | 14 | Address, Batch, Date, Drug, Quantity, Reservation, StorageZone, Storekeeper |
| WholesalerClient | 2 | 5 | Address, ContactInfo, Money |

## Поля и методы по папкам

### Общее (`common`)

| Класс | Роль | Поля | Методы |
|---|---|---|---|
| Address | почтовый адрес склада, клиента или остановки | `city_`, `street_`, `building_`, `postal_code_` | `is_same_city`, `to_string` |
| ContactInfo | контактное лицо, телефон и почта с проверкой формата | `person_`, `phone_`, `email_` | `change_phone`, `masked_phone` |
| Date | календарная дата, внутри номер дня | `day_number_` | `plus_days`, `days_until`, `to_string` |
| DatePeriod | период с датами начала и конца: срок годности, договор, лицензия | `from_`, `to_` | `contains`, `days_left`, `prolong` |
| DocumentNumerator | выдаёт номера документов по порядку | `prefix_`, `issued_count_` | `next` |
| Money | деньги в целых копейках | `kopecks_` | `times`, `part`, `percent`, `is_positive`, `to_string` |
| Quantity | количество упаковок, не бывает отрицательным | `packs_` | `is_zero`, `boxes_needed` |

### Каталог (`catalog`)

| Класс | Роль | Поля | Методы |
|---|---|---|---|
| ActiveSubstance | действующее вещество и дозировка, по ним ищутся аналоги | `international_name_`, `dose_mg_` | `is_same_as`, `to_string` |
| DosageForm | лекарственная форма, размер упаковки и температура хранения | `kind_`, `units_per_pack_`, `min_celsius_`, `max_celsius_` | `needs_cold`, `accepts_temperature`, `to_string` |
| Drug | абстрактный препарат, общие правила продажи и хранения | `sku_`, `name_`, `substance_`, `form_`, `manufacturer_` | `sale_note`, `max_markup_percent`, `required_license`, `storage_kind`, `order_limit`, `is_returnable`, `is_analog_of`, `label` |
| OverTheCounterDrug | безрецептурный препарат (наследник `Drug`) | `min_age_` | `is_allowed_for_age`, переопределяет `sale_note`, `max_markup_percent`, `required_license` |
| PrescriptionDrug | рецептурный препарат (наследник `Drug`) | `recipe_valid_days_`, `packs_per_recipe_` | `is_recipe_valid`, `recipes_needed`, переопределяет `sale_note`, `max_markup_percent`, `required_license` |
| ControlledDrug | препарат строгого учёта: сейф, лицензия, предел на заказ (наследник `Drug`) | `control_list_`, `max_packs_per_order_` | переопределяет `sale_note`, `max_markup_percent`, `required_license`, `storage_kind`, `order_limit`, `is_returnable` |
| DrugCatalog | каталог, владеет препаратами | `drugs_` | `add`, `contains`, `find`, `find_analogs`, `search_by_name` |
| Manufacturer | производитель и его сертификат GMP | `name_`, `country_`, `contacts_`, `gmp_valid_until_` | `is_domestic`, `has_valid_gmp`, `renew_gmp` |

### Партии и качество (`quality`)

| Класс | Роль | Поля | Методы |
|---|---|---|---|
| Batch | партия препарата со сроком годности и статусом | `number_`, `drug_`, `shelf_life_`, `purchase_price_`, `status_` | `release`, `recall`, `is_expired`, `is_sellable`, `ensure_sellable` |
| BatchRecall | отзыв партии: сколько продано, сколько вернули, срок | `batch_number_`, `reason_`, `severity_`, `announced_`, `sold_`, `recovered_` | `deadline`, `remaining`, `register_recovered`, `is_completed`, `is_overdue`, `requires_public_warning` |
| License | лицензия клиента, может быть приостановлена | `number_`, `kind_`, `validity_`, `is_suspended_` | `covers`, `suspend`, `restore`, `prolong` |
| QualityCertificate | сертификат качества на одну партию | `number_`, `laboratory_`, `batch_number_`, `valid_until_` | `confirms` |

### Клиенты (`clients`)

| Класс | Роль | Поля | Методы |
|---|---|---|---|
| Client | абстрактный клиент: лицензии, договор, кредит | `id_`, `name_`, `address_`, `contacts_`, `credit_`, `licenses_`, `contract_` | `category`, `payment_delay_days`, `min_order_total`, `add_license`, `has_license`, `ensure_may_buy`, `sign_contract`, `active_contract`, `needs_new_contract`, `take_credit`, `repay_credit` |
| PharmacyClient | аптека или сеть аптек (наследник `Client`) | `outlets_` | `open_outlet`, `has_outlet_in`, `is_large_chain`, переопределяет `category`, `payment_delay_days` |
| HospitalClient | больница (наследник `Client`) | `beds_count_`, `is_state_funded_` | `monthly_need`, переопределяет `category`, `payment_delay_days` |
| WholesalerClient | оптовик с минимальной суммой заказа (наследник `Client`) | `regions_`, `min_order_total_` | `add_region`, `serves_region`, переопределяет `category`, `payment_delay_days`, `min_order_total` |
| ClientRegistry | реестр, владеет клиентами | `clients_` | `add`, `contains`, `find`, `total_debt`, `with_expiring_contracts` |
| Contract | договор со скидкой и сроком | `number_`, `period_`, `discount_percent_`, `is_terminated_` | `is_active`, `is_expiring_soon`, `terminate`, `prolong` |
| CreditLimit | кредитный лимит и занятая часть | `limit_`, `used_` | `available`, `take`, `repay`, `increase` |

### Сотрудники (`staff`)

| Класс | Роль | Поля | Методы |
|---|---|---|---|
| Employee | абстрактный сотрудник: оклад плюс премия | `id_`, `full_name_`, `hired_`, `base_salary_` | `position`, `bonus`, `start_new_month`, `ensure_can_leave`, `salary`, `raise_salary`, `experience_years` |
| Manager | менеджер, премия с продаж своим клиентам (наследник `Employee`) | `commission_percent_`, `month_sales_`, `client_ids_` | `assign_client`, `serves`, `register_sale`, переопределяет `position`, `bonus`, `start_new_month` |
| Storekeeper | кладовщик, премия за собранные заказы, допуск к сейфу (наследник `Employee`) | `has_safe_access_`, `picked_orders_` | `grant_safe_access`, `revoke_safe_access`, `register_picking`, переопределяет `position`, `bonus`, `start_new_month` |
| Driver | водитель, премия за километры, права и рейс (наследник `Employee`) | `license_valid_until_`, `is_on_trip_`, `month_km_` | `ensure_can_drive`, `start_trip`, `finish_trip`, переопределяет `position`, `bonus`, `start_new_month`, `ensure_can_leave` |
| Payroll | расчёт зарплаты и удержаний | `income_tax_percent_`, `pension_percent_`, `paid_total_` | `deductions_from`, `net_salary`, `month_total`, `close_month` |
| StaffRegistry | штат, владеет сотрудниками | `managers_`, `storekeepers_`, `drivers_` | `hire`, `fire`, `all`, `find`, `find_storekeeper`, `find_driver`, `find_manager_of` |

### Склад (`warehouse`)

| Класс | Роль | Поля | Методы |
|---|---|---|---|
| InventoryCheck | инвентаризация: пересчёт и исправление остатков | `date_`, `counted_`, `is_applied_` | `record_count`, `discrepancies`, `apply_to` |
| Reservation | часть партии, отложенная под заказ | `order_number_`, `batch_number_`, `quantity_` | `belongs_to`, `is_from_batch` |
| StockItem | остаток партии на полке: лежит и зарезервировано | `batch_`, `on_hand_`, `reserved_` | `available`, `reserve`, `release`, `ship`, `write_off_free`, `correct_to`, `recall_batch` |
| StorageZone | абстрактная зона склада | `code_`, `capacity_`, `log_`, `items_` | `kind`, `is_ready`, `open_for`, `record_temperature`, `ensure_ready`, `used`, `can_fit`, `put`, `find_item`, `write_off_unsellable`, `summary` |
| RoomZone | обычная зона, следит ещё и за влажностью (наследник `StorageZone`) | `max_humidity_percent_`, `humidity_percent_` | `record_humidity`, переопределяет `kind`, `is_ready` |
| ColdZone | холодильник, следит за числом нарушений (наследник `StorageZone`) | `max_violations_` | `complete_service`, переопределяет `kind`, `is_ready` |
| SafeZone | сейф, пускает по допуску и ведёт журнал (наследник `StorageZone`) | `access_journal_` | переопределяет `kind`, `open_for` |
| TemperatureLog | журнал температуры зоны | `min_celsius_`, `max_celsius_`, `readings_` | `record`, `is_in_range`, `violations_count`, `average`, `clear` |
| Warehouse | склад: приёмка, резерв, отгрузка, отзыв, списание | `name_`, `address_`, `zones_`, `reservations_` | `add_zone`, `record_temperature`, `accept`, `available`, `ensure_available`, `reserve`, `release`, `ship`, `recall`, `write_off_unsellable`, `on_hand`, `correct_stock`, `stock_value`, `expiring_batches` |

### Продажи (`sales`)

| Класс | Роль | Поля | Методы |
|---|---|---|---|
| Discount | абстрактное правило скидки | `name_` | `percent_for` |
| VolumeDiscount | скидка за количество (наследник `Discount`) | `threshold_`, `percent_` | переопределяет `percent_for` |
| ContractDiscount | скидка по договору с пределом компании (наследник `Discount`) | `max_percent_` | переопределяет `percent_for` |
| Order | заказ с конечным автоматом статусов | `number_`, `client_`, `created_`, `status_`, `items_`, `delivered_on_` | `add_item`, `remove_item`, `apply_discount`, `item`, `quantity_of`, `total_packs`, `total`, `drugs`, `ensure_status`, `confirm`, `mark_shipped`, `mark_delivered`, `close`, `cancel`, `days_since_delivery`, `register_return` |
| OrderDesk | оформление заказов, владеет заказами | `prices_`, `discounts_`, `orders_`, `order_numbers_` | `add_discount`, `set_price`, `create_order`, `find_order`, `add_item`, `confirm`, `cancel`, `count_with_status`, `count_in_work` |
| OrderItem | позиция заказа: препарат, количество, цена, скидка | `drug_`, `quantity_`, `unit_price_`, `discount_percent_`, `returned_` | `increase`, `apply_discount`, `cost_of`, `total`, `returnable`, `register_return` |
| PriceList | прайс-лист с пределом надбавки | `name_`, `prices_` | `set_price`, `has_price`, `price_of`, `cheapest` |
| ProductReturn | заявка на возврат товара и её правила | `number_`, `order_number_`, `sku_`, `quantity_`, `reason_`, `requested_` | `ensure_allowed`, `refund_amount`, `apply_to` |

### Финансы (`finance`)

| Класс | Роль | Поля | Методы |
|---|---|---|---|
| Accounting | бухгалтерия: счета, оплаты, расходы, возвраты, НДС | `account_`, `budget_account_`, `taxes_`, `invoices_`, `refunds_`, `income_`, `expenses_`, `vat_due_`, `invoice_numbers_`, `payment_numbers_` | `issue_invoice`, `find_invoice`, `register_payment`, `ensure_can_pay`, `pay_expense`, `refund`, `pay_vat`, `receivable`, `overdue_count`, `profit`, `profit_tax` |
| BankAccount | банковский счёт | `number_`, `balance_`, `operations_` | `deposit`, `withdraw`, `transfer_to`, `can_withdraw`, `turnover` |
| Invoice | счёт за заказ, долг и пеня | `number_`, `order_number_`, `amount_`, `vat_`, `due_`, `payments_` | `add_payment`, `paid_total`, `debt`, `is_paid`, `is_overdue`, `penalty` |
| Payment | платёж и комиссия | `number_`, `amount_`, `method_`, `paid_on_` | `fee`, `net_amount` |
| Refund | возврат денег клиенту | `return_number_`, `amount_`, `created_`, `is_paid_out_` | `pay_out_from` |
| TaxCalculator | НДС и налог на прибыль | `vat_percent_`, `profit_tax_percent_` | `vat_included_in`, `profit_tax` |

### Доставка (`delivery`)

| Класс | Роль | Поля | Методы |
|---|---|---|---|
| DeliveryService | парк машин и история отгрузок | `vehicles_`, `shipments_`, `shipment_numbers_` | `add_vehicle`, `pick_vehicle`, `dispatch`, `find_shipment`, `complete`, `packs_shipped_from`, `service_vehicles` |
| Route | маршрут, его длина и время | `from_`, `to_`, `distance_km_`, `stops_` | `add_stop`, `travel_hours`, `is_local`, `to_string` |
| Shipment | отгрузка заказа: партии, машина, водитель | `number_`, `order_number_`, `route_`, `lots_`, `vehicle_plate_`, `driver_id_`, `status_` | `dispatch`, `complete`, `total_packs`, `packs_from_batch` |
| Vehicle | абстрактная машина: рейс, обслуживание, цена километра | `plate_number_`, `capacity_`, `km_since_service_`, `is_on_trip_` | `can_carry`, `cost_per_km`, `can_carry_all`, `can_fit`, `trip_cost`, `start_trip`, `finish_trip`, `needs_service`, `complete_service` |
| Van | фургон, может иметь сейф (наследник `Vehicle`) | `has_safe_box_` | переопределяет `can_carry`, `cost_per_km` |
| RefrigeratedTruck | рефрижератор с температурой кузова (наследник `Vehicle`) | `cabin_celsius_`, `is_cooling_broken_` | `set_cabin_temperature`, `report_cooling_fault`, `repair_cooling`, переопределяет `can_carry`, `cost_per_km` |

### Компания (`company`)

| Класс | Роль | Поля | Методы |
|---|---|---|---|
| CompanyReport | снимок показателей на дату | `date_`, `income_`, `expenses_`, `profit_`, `profit_tax_`, `receivable_`, `stock_value_`, `closed_orders_`, `orders_in_work_`, `overdue_invoices_`, `expiring_batches_` | `net_profit`, `has_warnings`, `to_text` |
| PharmaCompany | фасад: сценарии компании целиком | `name_`, `catalog_`, `clients_`, `staff_`, `warehouse_`, `sales_`, `accounting_`, `payroll_`, `delivery_`, `recalls_`, `return_numbers_` | `add_drug`, `register_client`, `hire`, `fire`, `raise_salary`, `add_vehicle`, `add_discount`, `record_temperature`, `receive_batch`, `create_order`, `add_to_order`, `remove_from_order`, `confirm_order`, `cancel_order`, `ship_order`, `deliver_order`, `pay_order`, `accept_return`, `recall_batch`, `register_recovered`, `write_off`, `take_inventory`, `pay_salaries`, `pay_vat`, `service_vehicles`, `cheapest_analog`, `report` |

## Исключения

Все наследуют `PharmaError`, а он `std::runtime_error`, поэтому меню ловит любую ошибку домена одним `catch`.

| Исключение | Когда бросается |
|---|---|
| PharmaError | сам не бросается, общий предок |
| InvalidValueError | в конструктор или метод передано недопустимое значение: пустое название, отрицательное количество, скидка больше 100%, превышен предел строгого учёта в заказе |
| NotFoundError | нет объекта с таким номером: препарата, клиента, заказа, партии, зоны, сотрудника, счёта |
| DuplicateError | объект с таким номером уже есть: артикул, партия, зона, машина, табельный номер |
| InvalidStateError | действие запрещено в текущем состоянии: отгрузить черновик, отозвать партию дважды, уволить водителя в рейсе |
| InsufficientStockError | на складе доступно меньше, чем просят. Хранит оба числа |
| ExpiredBatchError | у партии истёк срок годности при приёмке или отгрузке |
| BatchBlockedError | партия на карантине или отозвана, либо сертификат выдан на другую партию или просрочен |
| StorageConditionError | препарат не подходит зоне, зона вышла за температуру или влажность, нет машины с нужными условиями |
| CapacityError | груз не помещается в зону склада или в машину |
| AccessDeniedError | кладовщик без допуска открывает сейф |
| LicenseError | у клиента нет действующей лицензии на препарат, у водителя истекли права |
| ContractError | с клиентом нет действующего договора |
| CreditLimitError | заказ не помещается в кредитный лимит |
| PaymentError | на счёте не хватает денег, платёж нулевой, больше долга или больше предела наличных |
| ReturnError | препарат не подлежит возврату, вышел срок или возвращают больше, чем купили |

## Статистика

| Показатель | Требуется | Есть |
|---|---|---|
| Классы без исключений | 50 | 63 |
| Классы исключений | 12 | 16 |
| Поля | 150 | 214 |
| Поведения | 100 | 282 |
| Ассоциации | 30 | 190 |

Правила подсчёта:

- **Классы.** Только `class` из `src/lib`. Перечисления, классы меню и вложенные структуры не входят.
- **Поля.** Объявленные в самом классе, унаследованные не считаются. Два поля `InsufficientStockError` тоже не входят.
- **Поведения.** Публичные методы, которые класс вводит сам. Перегрузки с одним именем (`hire`) считаются за одно. Не входят 41 переопределения виртуальных методов, 115 геттеров, 22 закрытых методов, конструкторы и все операторы. В столбце «Методы» переопределения учтены, поэтому сумма по столбцу 323.
- **Ассоциации.** Пары «класс и другой класс домена в его поле или параметре метода», каждая пара один раз. Наследование (16 связей) не входит. Без простых классов из `common`, таких как `Money` и `Date`, пар 101.
