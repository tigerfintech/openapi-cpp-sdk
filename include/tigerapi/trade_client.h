//
// Created by sukai on 2022/12/23.
//

#ifndef TIGERAPI_TRADE_CLIENT_H
#define TIGERAPI_TRADE_CLIENT_H


#include "tiger_client.h"
#include "enums.h"
#include "service_types.h"
#include "utils.h"
#include "model.h"


namespace TIGER_API {
    class OPENAPI_EXPORT TradeClient : public TigerClient {
    public:
        explicit TradeClient(const ClientConfig &cf);

        /** Get account list **/
        value get_accounts();

        /**
         * Get asset (applicable to prime/paper accounts)
         * @param account
         * @param base_currency Currency
         * @return
         */
        value get_prime_asset(const utility::string_t & account = U(""), const utility::string_t & base_currency = U("USD"));

        value get_prime_asset(const utility::string_t &account, Currency base_currency = Currency::USD);

        /**
         * Get asset valued with an explicit quote type.
         * asset_quote_type carries no default so these overloads never compete with
         * the fully-defaulted ones above. Only US stocks have an overnight session.
         */
        value get_prime_asset(const utility::string_t &account, const utility::string_t &base_currency,
                              AssetQuoteType asset_quote_type);

        value get_prime_asset(const utility::string_t &account, Currency base_currency,
                              AssetQuoteType asset_quote_type);

        PortfolioAccount get_prime_portfolio(const utility::string_t &account = U(""), const utility::string_t &base_currency = U("USD"));

        PortfolioAccount get_prime_portfolio(const utility::string_t &account, const utility::string_t &base_currency,
                                             AssetQuoteType asset_quote_type);

        /**
         * Get asset (applicable to global/prime/paper accounts)
         */
        value get_asset(utility::string_t account = U(""), const value &sub_accounts = value::array(), bool segment = false,
                        bool market_value = false);

        value get_asset(utility::string_t account, const value &sub_accounts, bool segment, bool market_value,
                        AssetQuoteType asset_quote_type);

        /**
         * Get position
         * @param account Account, default is account in config file
         * @param sec_type Security type STK/FUT/OPT
         * @param currency
         * @param market
         * @param symbol
         * @param sub_accounts
         * @param expiry
         * @param strike
         * @param right
         * @return
         */
        value get_positions(utility::string_t account = U(""), SecType sec_type = SecType::ALL, Currency currency = Currency::ALL,
                            Market market = Market::ALL,
                            utility::string_t symbol = U(""), const value &sub_accounts = value::array(), time_t expiry = -1,
                            utility::string_t strike = U(""), Right right = Right::ALL);

        value get_positions(const utility::string_t &account, const utility::string_t &sec_type = U(""), const utility::string_t &currency = U("ALL"),
                            const utility::string_t &market = U("ALL"),
                            const utility::string_t &symbol = U(""), const value &sub_accounts = value::array(), time_t expiry = -1,
                            utility::string_t strike = U(""), const utility::string_t &right = U(""));

        vector<Position> get_position_list(utility::string_t account = U(""), utility::string_t sec_type = U(""), utility::string_t currency = U("ALL"),
                            utility::string_t market = U("ALL"),
                            utility::string_t symbol = U(""), const value &sub_accounts = value::array(), time_t expiry = -1,
                                           utility::string_t strike = U(""), utility::string_t right = U(""));

        /**
         * Get position valued with an explicit quote type.
         * The two-argument forms are shorthand for "this account, no filters, this quote
         * type" so callers do not have to spell out every filter just to pass the quote
         * type. Only US stocks have an overnight session.
         */
        value get_positions(const utility::string_t &account, AssetQuoteType asset_quote_type);

        value get_positions(utility::string_t account, SecType sec_type, Currency currency, Market market,
                            utility::string_t symbol, const value &sub_accounts, time_t expiry,
                            utility::string_t strike, Right right, AssetQuoteType asset_quote_type);

        value get_positions(const utility::string_t &account, const utility::string_t &sec_type, const utility::string_t &currency,
                            const utility::string_t &market, const utility::string_t &symbol, const value &sub_accounts,
                            time_t expiry, utility::string_t strike, const utility::string_t &right,
                            AssetQuoteType asset_quote_type);

        vector<Position> get_position_list(const utility::string_t &account, AssetQuoteType asset_quote_type);

        vector<Position> get_position_list(utility::string_t account, utility::string_t sec_type, utility::string_t currency,
                            utility::string_t market, utility::string_t symbol, const value &sub_accounts, time_t expiry,
                            utility::string_t strike, utility::string_t right, AssetQuoteType asset_quote_type);
        /**
         * Get order list
         * @param account
         * @param sec_type
         * @param market
         * @param symbol
         * @param start_date
         * @param end_date
         * @param limit
         * @param is_brief
         * @param states
         * @param sort_by
         * @param seg_type
         * @return
         */
        value get_orders(const utility::string_t &account = U(""), const utility::string_t &sec_type = U(""),
                         const utility::string_t &market = U("ALL"),
                         const utility::string_t &symbol = U(""), time_t start_date = -1, time_t end_date = -1, int limit = 100,
                         bool is_brief = false, const value &states = value::array(), const utility::string_t &sort_by = U(""),
                         const utility::string_t &seg_type = U(""));

        value get_orders(utility::string_t account, SecType sec_type = SecType::ALL,
                         Market market = Market::ALL,
                         utility::string_t symbol = U(""), time_t start_date = -1, time_t end_date = -1, int limit = 100,
                         bool is_brief = false, const value &states = value::array(),
                         OrderSortBy sort_by = OrderSortBy::LATEST_STATUS_UPDATED,
                         SegmentType seg_type = SegmentType::SEC);

        /** Get active orders **/
        value get_active_orders(utility::string_t account = U(""), utility::string_t sec_type = U(""),
                                utility::string_t market = U("ALL"),
                                utility::string_t symbol = U(""), time_t start_date = -1, time_t end_date = -1, unsigned long long parent_id = 0,
                                utility::string_t sort_by = U(""),
                                utility::string_t seg_type = U(""));

        value get_active_orders(utility::string_t account, SecType sec_type = SecType::ALL,
                                Market market = Market::ALL,
                                utility::string_t symbol = U(""), time_t start_date = -1, time_t end_date = -1, unsigned long long parent_id = 0,
                                OrderSortBy sort_by = OrderSortBy::LATEST_STATUS_UPDATED,
                                SegmentType seg_type = SegmentType::SEC);

        /** Get filled orders **/
        value get_filled_orders(utility::string_t account = U(""), utility::string_t sec_type = U(""),
                                utility::string_t market = U("ALL"),
                                utility::string_t symbol = U(""), time_t start_date = -1, time_t end_date = -1, unsigned long long parent_id = 0,
                                utility::string_t sort_by = U(""),
                                utility::string_t seg_type = U(""));

        value get_filled_orders(utility::string_t account, SecType sec_type = SecType::ALL,
                                Market market = Market::ALL,
                                utility::string_t symbol = U(""), time_t start_date = -1, time_t end_date = -1, unsigned long long parent_id = 0,
                                OrderSortBy sort_by = OrderSortBy::LATEST_STATUS_UPDATED,
                                SegmentType seg_type = SegmentType::SEC);

        /** Get inactive orders **/
        value get_inactive_orders(utility::string_t account = U(""), utility::string_t sec_type = U(""),
                                  utility::string_t market = U("ALL"),
                                  utility::string_t symbol = U(""), time_t start_date = -1, time_t end_date = -1, unsigned long long parent_id = 0,
                                  utility::string_t sort_by = U(""),
                                  utility::string_t seg_type = U(""));

        value get_inactive_orders(utility::string_t account, SecType sec_type = SecType::ALL,
                                  Market market = Market::ALL,
                                  utility::string_t symbol = U(""), time_t start_date = -1, time_t end_date = -1, unsigned long long parent_id = 0,
                                  OrderSortBy sort_by = OrderSortBy::LATEST_STATUS_UPDATED,
                                  SegmentType seg_type = SegmentType::SEC);

        Order get_order(unsigned long long id, bool is_brief=false);
        value get_transactions(utility::string_t account, long long order_id);
        // start_time/end_time are deprecated and will be removed in a future version; use since_date/to_date (yyyyMMdd) instead
        value get_transactions(utility::string_t account, utility::string_t symbol, utility::string_t sec_type = U(""),
                               long start_time = -1, time_t end_time = -1,
                               int limit = 100, utility::string_t expiry = U(""), utility::string_t strike = U(""), utility::string_t right = U(""),
                               long long order_id = 0,
                               utility::string_t since_date = U(""), utility::string_t to_date = U(""));

        value cancel_order(unsigned long long id);
        value place_order(value &order);
        value place_order(Order &order);
        value modify_order(Order &order);
        value modify_order(Order &order, double limit_price=0, long total_quantity=0,  double aux_price=0,
                           double trail_stop_price=0, double trailing_percent=0, double percent_offset=0,
                           utility::string_t time_in_force=U(""), bool outside_rth=false, time_t expire_time=0);


        // Returns raw contract JSON, including the optional orderCapabilities array.
        // Each capability contains orderType, timeInForce, and tradingSessionType.
        // Check for a missing or null array before iterating its entries.
        value get_contract(utility::string_t symbol, utility::string_t sec_type, utility::string_t currency = U(""), utility::string_t exchange = U(""), time_t expiry = -1,
                           utility::string_t strike = U(""), utility::string_t right = U(""));
        value
        get_contract(utility::string_t symbol, SecType sec_type = SecType::STK, Currency currency = Currency::ALL, utility::string_t exchange = U(""), time_t expiry = -1,
                     utility::string_t strike = U(""), Right right = Right::ALL);
        // Returns contract objects with their original orderCapabilities values, when present.
        value get_contracts(const value &symbols, utility::string_t sec_type, utility::string_t currency = U(""), utility::string_t exchange = U(""), time_t expiry = -1,
                            utility::string_t strike = U(""), utility::string_t right = U(""));
        value get_quote_contract(utility::string_t symbol, utility::string_t sec_type, utility::string_t expiry);

        value get_estimate_tradable_quantity(Order &order, utility::string_t seg_type = U("SEC"));
        value get_analytics_asset(utility::string_t account, utility::string_t start_date, utility::string_t end_date,
                                  utility::string_t seg_type = U("SEC"), utility::string_t currency = U("USD"),
                                  utility::string_t sub_account = U(""));

        value get_segment_fund_history(int limit = 0);
        value get_segment_fund_available(utility::string_t from_segment, utility::string_t currency = U("USD"));
        value transfer_segment_fund(utility::string_t from_segment, utility::string_t to_segment, double amount, utility::string_t currency = U("USD"));
        value place_forex_order(utility::string_t seg_type, utility::string_t source_currency, utility::string_t target_currency, double source_amount);

        /** Preview order **/
        value preview_order(Order &order);

        /** Get aggregate assets **/
        value get_aggregate_assets(utility::string_t account = U(""), utility::string_t seg_type = U(""), utility::string_t base_currency = U(""));

        value get_aggregate_assets(utility::string_t account, utility::string_t seg_type, utility::string_t base_currency,
                                   AssetQuoteType asset_quote_type);

        /** Cancel segment fund transfer **/
        value cancel_segment_fund(long long id);

        /** Get funding history (transfer fund records) **/
        value get_funding_history(utility::string_t seg_type = U(""));

        /** Get fund details **/
        value get_fund_details(const value &seg_types = value::null(), utility::string_t account = U(""),
                               utility::string_t fund_type = U(""), utility::string_t currency = U(""),
                               int start = 0, int limit = 0, utility::string_t start_date = U(""), utility::string_t end_date = U(""));

        /** Transfer position between accounts **/
        value transfer_position(utility::string_t from_account, utility::string_t to_account,
                                const value &transfers = value::null(), utility::string_t market = U(""));

        /** Get position transfer records **/
        value get_position_transfer_records(utility::string_t since_date = U(""), utility::string_t to_date = U(""),
                                            utility::string_t status = U(""), utility::string_t market = U(""),
                                            utility::string_t symbol = U(""), utility::string_t account_id = U(""));

        /** Get position transfer detail **/
        value get_position_transfer_detail(utility::string_t transfer_id, utility::string_t account_id = U(""));

        /** Get position transfer external records **/
        value get_position_transfer_external_records(utility::string_t since_date = U(""), utility::string_t to_date = U(""),
                                                     utility::string_t status = U(""), utility::string_t market = U(""),
                                                     utility::string_t symbol = U(""), utility::string_t account_id = U(""));

        /** Option early exercise / abandon **/

        // Sentinel value for optional int parameters that are not set.
        static const int PARAM_NOT_SET = -1;

        /**
         * Submit an option early exercise or abandon (expire) request.
         * @param contract_id  Option contract ID
         * @param type         Exercise type: "Exercise" | "Expire"
         * @param quantity     Number of contracts (> 0)
         * @param executing_date  Execution date yyyy-MM-dd. Required when type=Exercise
         * @param is_force     Whether to force exercise. Required when type=Exercise (PARAM_NOT_SET = omit)
         * @param itm_rate     In-the-money rate 0-10. Optional, only for Expire type (PARAM_NOT_SET = omit)
         * @param account      Trading account; defaults to config account
         */
        value submit_option_exercise(long long contract_id, utility::string_t type, double quantity,
                                     utility::string_t executing_date = U(""), int is_force = PARAM_NOT_SET,
                                     int itm_rate = PARAM_NOT_SET, utility::string_t account = U(""));

        /**
         * Preview the stock position changes from an exercise/expire request.
         * @param contract_id      Option contract ID
         * @param type             Exercise type: "Exercise" | "Expire"
         * @param quantity         Number of contracts (> 0; required)
         * @param executing_date   Execution date yyyy-MM-dd. Required when type=Exercise
         * @param is_force         Whether to force exercise. Required when type=Exercise (PARAM_NOT_SET = omit)
         * @param itm_rate         In-the-money rate 0-10. Optional, only for Expire type (PARAM_NOT_SET = omit)
         * @param account          Trading account; defaults to config account
         */
        value check_option_exercise(long long contract_id, utility::string_t type, double quantity,
                                    utility::string_t executing_date = U(""), int is_force = PARAM_NOT_SET,
                                    int itm_rate = PARAM_NOT_SET, utility::string_t account = U(""));

        /**
         * Query paginated option exercise/expire records.
         * @param exercise_type  Filter by type: "Exercise" | "Expire" (empty = all)
         * @param status         Filter by status: "New" | "Cancel" | "Success" | "Fail"
         * @param symbol         Filter by underlying symbol
         * @param order_by       Sort field: "symbol" | "expire_date" | "strike" | "is_call"
         * @param page           Page number (1-based)
         * @param size           Page size (1-100)
         * @param account        Trading account; defaults to config account
         */
        value get_option_exercise_records(utility::string_t exercise_type = U(""), utility::string_t status = U(""),
                                          utility::string_t symbol = U(""), utility::string_t order_by = U(""),
                                          int page = 1, int size = 20, utility::string_t account = U(""));

        /**
         * Query option positions available for exercise or abandon.
         * @param type     Exercise type: "Exercise" | "Expire"
         * @param account  Trading account; defaults to config account
         */
        value get_option_exercise_positions(utility::string_t type, utility::string_t account = U(""));

        /**
         * Cancel a pending option exercise request.
         * @param exercise_id  Exercise record ID (from get_option_exercise_records)
         * @param account      Trading account; defaults to config account
         */
        value cancel_option_exercise(long long exercise_id, utility::string_t account = U(""));


    private:
        value get_account_param(const utility::string_t &account=U(""));

        void set_secret_key(value &obj);

        // Serialize advanced order fields (iceberg, amount, combo, algo, OCA, attached)
        // into obj. resolved_account is passed to OCA sub-orders.
        static void serialize_advanced_order_fields(value &obj, const Order &order, const utility::string_t &resolved_account);

        // Shared response parser behind both get_prime_portfolio overloads.
        static PortfolioAccount parse_prime_portfolio(const value &asset);

        // Shared request builders behind the asset / position endpoints.
        // In each, asset_quote_type is the enum name ("ETH" / "RTH" / "OVERNIGHT");
        // an empty string omits the field, so the overloads that predate it keep
        // producing byte-identical payloads.
        value build_positions_request(const utility::string_t &account, const utility::string_t &sec_type,
                                      const utility::string_t &currency, const utility::string_t &market,
                                      const utility::string_t &symbol, const value &sub_accounts, time_t expiry,
                                      const utility::string_t &strike, const utility::string_t &right,
                                      const utility::string_t &asset_quote_type);

        value build_prime_asset_request(const utility::string_t &account, const utility::string_t &base_currency,
                                        const utility::string_t &asset_quote_type);

        value build_asset_request(const utility::string_t &account, bool segment, bool market_value,
                                  const utility::string_t &asset_quote_type);

        value build_aggregate_assets_request(const utility::string_t &account, const utility::string_t &seg_type,
                                             const utility::string_t &base_currency,
                                             const utility::string_t &asset_quote_type);
    };
}


#endif //TIGERAPI_TRADE_CLIENT_H
