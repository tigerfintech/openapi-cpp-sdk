//
// Created by sukai on 2022/12/21.
//

#ifndef TIGERAPI_QUOTE_CLIENT_H
#define TIGERAPI_QUOTE_CLIENT_H

#include <boost/optional.hpp>
#include "tiger_client.h"
#include "client_config.h"
#include "enums.h"
#include "service_types.h"
#include "model.h"


namespace TIGER_API {
    class OPENAPI_EXPORT QuoteClient : public TigerClient {
    public:
        explicit QuoteClient(const ClientConfig &cf, bool is_grab_permission = true);
        value grab_quote_permission();
        value get_quote_permission();

        /** Stock quote related api **/

        value get_symbols(Market market = Market::ALL, bool include_otc=false);
        value get_all_symbol_names(Market market = Market::ALL, bool include_otc=false);
        value get_all_symbol_names(utility::string_t market = U("ALL"), bool include_otc=false);
        value get_market_state(utility::string_t market);
        value get_trading_calendar(Market market, utility::string_t begin_date, utility::string_t end_date);
        value get_trading_calendar(utility::string_t market, utility::string_t begin_date, utility::string_t end_date);
        value get_quote_stock_trade(const value &symbols);
        value get_brief(const value &symbols, bool include_hour_trading=false, bool include_ask_bid=false, QuoteRight right=QuoteRight::br);
        value get_stock_detail(const value &symbols, utility::string_t lang=U(""), utility::string_t sec_type=U(""));
        value get_timeline(const value &symbols, bool include_hour_trading=false, time_t begin_time=-1);
        value get_timeline(const value &symbols, bool include_hour_trading, time_t begin_time, SecType sec_type);
        value get_history_timeline(const value &symbols, utility::string_t date, QuoteRight right=QuoteRight::br);
        value get_kline(const value &symbols, BarPeriod period=BarPeriod::DAY, time_t begin_time=-1, time_t end_time=-1,
                         QuoteRight right=QuoteRight::br, int limit=251, utility::string_t page_token=U(""));
        value get_kline(const value &symbols, BarPeriod period, time_t begin_time, time_t end_time,
                         QuoteRight right, int limit, utility::string_t page_token, SecType sec_type);
        value get_kline(const value &symbols, BarPeriod period, time_t begin_time, time_t end_time,
                         QuoteRight right, int limit, utility::string_t page_token, TradingSession trade_session);
        value get_kline(const value &symbols, BarPeriod period, time_t begin_time, time_t end_time,
                         QuoteRight right, int limit, utility::string_t page_token, TradingSession trade_session,
                         SecType sec_type);
        value get_kline(const value &symbols, utility::string_t period, time_t begin_time=-1, time_t end_time=-1,
                         utility::string_t right=U("br"), int limit=251, utility::string_t page_token=U(""));
        value get_kline(const value &symbols, utility::string_t period, time_t begin_time, time_t end_time,
                         utility::string_t right, int limit, utility::string_t page_token, SecType sec_type);
        value get_kline(const value &symbols, utility::string_t period, time_t begin_time, time_t end_time,
                         utility::string_t right, int limit, utility::string_t page_token, TradingSession trade_session);
        value get_kline(const value &symbols, utility::string_t period, time_t begin_time, time_t end_time,
                         utility::string_t right, int limit, utility::string_t page_token, TradingSession trade_session,
                         SecType sec_type);
        vector<Kline> get_kline(const value &symbols, utility::string_t period, time_t begin_time=-1, time_t end_time=-1,
                               int limit=251, utility::string_t right=U("br"), utility::string_t page_token=U(""));
        vector<Kline> get_kline(const value &symbols, utility::string_t period, time_t begin_time, time_t end_time,
                                int limit, utility::string_t right, utility::string_t page_token, SecType sec_type);
        vector<Kline> get_kline(const value &symbols, utility::string_t period, time_t begin_time, time_t end_time,
                                int limit, utility::string_t right, utility::string_t page_token,
                                TradingSession trade_session);
        vector<Kline> get_kline(const value &symbols, utility::string_t period, time_t begin_time, time_t end_time,
                                int limit, utility::string_t right, utility::string_t page_token,
                                TradingSession trade_session, SecType sec_type);
        value get_trade_tick(const value &symbols, TradingSession trade_session=TradingSession::Regular, long begin_index=-1,
                             long end_index=-1, int limit=100);
        value get_trade_tick(const value &symbols, long begin_index=-1,
                             long end_index=-1, utility::string_t trade_session=U("Regular"), int limit=100);
        value get_quote_real_time_value(const value &symbols);
        value get_quote_real_time_value(const value &symbols, SecType sec_type);
        value get_quote_real_time_value(const value &symbols, bool include_overnight);
        value get_quote_real_time_value(const value &symbols, SecType sec_type, bool include_overnight);
        vector<RealtimeQuote> get_quote_real_time(const value &symbols);
        vector<RealtimeQuote> get_quote_real_time(const value &symbols, SecType sec_type);
        vector<RealtimeQuote> get_quote_real_time(const value &symbols, bool include_overnight);
        vector<RealtimeQuote> get_quote_real_time(const value &symbols, SecType sec_type, bool include_overnight);
        value get_quote_delay(const value &symbols);
        value get_quote_shortable_stocks(const value &symbols);
        value get_quote_depth(const value &symbols, Market market = Market::US);
        value get_quote_depth(const value &symbols, Market market, TradingSession trade_session);
        value get_stock_broker(utility::string_t symbol, int limit=40, utility::string_t lang=U(""), utility::string_t sec_type=U(""));
        value get_capital_distribution(utility::string_t symbol, Market market = Market::US, utility::string_t lang=U(""));
        value get_capital_flow(utility::string_t symbol, Market market = Market::US, CapitalPeriod period = CapitalPeriod::DAY,
                              time_t begin_time=-1, time_t end_time=-1, int limit=200);
        value get_capital_flow(utility::string_t symbol, utility::string_t market, utility::string_t period = U("day"),
                              time_t begin_time=-1, time_t end_time=-1, int limit=200);

        /** Option quote related api **/
        value get_option_expiration(const value &symbols);
        /**
         * Query the option chain for one underlying and expiry.
         *
         * @param option_filter optional filter object, forwarded as `option_filter`.
         *        Wire shape (all members optional):
         *        { "in_the_money": bool,
         *          "implied_volatility": {"min": num, "max": num},
         *          "open_interest":      {"min": num, "max": num},
         *          "greeks": { "delta"|"gamma"|"vega"|"theta"|"rho": {"min": num, "max": num} } }
         * @param return_greek_value optional bool; set true to receive Greeks in the response.
         * @param timezone market timezone for the string-expiry overload; defaults to US/Eastern.
         */
        value get_option_chain(const utility::string_t symbol, time_t expiry, value option_filter= value::null(),
                               value return_greek_value= value::null());
        value get_option_chain(const utility::string_t symbol, utility::string_t expiry, value option_filter= value::null(),
                               value return_greek_value= value::null(),
                               utility::string_t timezone= U("US/Eastern"));
        value get_option_brief(value identifiers);
        value get_option_brief(const utility::string_t identifier);
        value get_option_kline_value(value identifiers, time_t begin_time, time_t end_time=4070880000000);
        vector<Kline> get_option_kline(value identifiers, time_t begin_time, time_t end_time=4070880000000);
        // Minute bars can include GTH/CURB; an omitted flag keeps the server default.
        value get_option_kline_value(value identifiers, time_t begin_time, time_t end_time,
                                     utility::string_t period, boost::optional<bool> with_hour_trading = boost::none);
        vector<Kline> get_option_kline(value identifiers, time_t begin_time, time_t end_time,
                                     utility::string_t period, boost::optional<bool> with_hour_trading = boost::none);
        value get_option_trade_tick(value identifiers);
        value get_option_symbols(utility::string_t market=U("HK"), utility::string_t lang=U(""));
        value get_option_depth(const value &symbols, utility::string_t market=U("US"));
        value get_option_timeline(const value &symbols, utility::string_t market=U("US"), time_t begin_time=-1);
        value get_option_analysis(const value &symbols, utility::string_t market=U("US"), utility::string_t lang=U(""));
        value get_warrant_real_time_quote(const value &symbols);
        value get_warrant_real_time_quote(const utility::string_t symbol);
        value get_warrant_filter(const utility::string_t symbol, int page_size = 100, int page = 0,
                                 utility::string_t sort_field_name = U(""), utility::string_t sort_dir = U("SortDir_Ascend"));


        /** Future quote related api **/
        value get_future_exchange(SecType sec_type=SecType::FUT);
        value get_future_contract_by_contract_code(utility::string_t contract_code);
        value get_future_contract_by_exchange_code(utility::string_t exchange_code);
        value get_future_contracts(utility::string_t type);
        value get_future_continuous_contracts(utility::string_t type);
        value get_future_current_contract(utility::string_t type);
        value get_future_kline(value contract_codes, utility::string_t period=U("day"), time_t begin_time=-1, time_t end_time=-1,
                               int limit=251, utility::string_t page_token=U(""));
        vector<Kline> get_future_kline(value contract_codes, BarPeriod period=BarPeriod::DAY, time_t begin_time=-1, time_t end_time=-1,
                               int limit=251, utility::string_t page_token=U(""));
        value get_future_real_time_quote_value(value contract_codes);
        vector<RealtimeQuote> get_future_real_time_quote(value contract_codes);
        value get_future_tick(utility::string_t contract_code, long begin_index=0, long end_index=100, int limit=1000);
        value get_future_trading_date(utility::string_t contract_code, utility::string_t trading_date);
        value get_future_depth(value contract_codes, utility::string_t lang=U(""));
        value get_future_history_main_contract(value contract_codes, time_t begin_time=-1, time_t end_time=-1);

        /** Fund quote related api **/
        value get_fund_symbols(utility::string_t lang=U(""));
        value get_fund_contracts(const value &symbols, utility::string_t lang=U(""));
        value get_fund_quote(const value &symbols, utility::string_t lang=U(""));
        value get_fund_history_quote(const value &symbols, time_t begin_time=-1, time_t end_time=-1, int limit=200, utility::string_t lang=U(""));

        /** Financial related api **/
        value get_financial_daily(const value &symbols, utility::string_t market, const value &fields,
                               utility::string_t begin_date=U(""), utility::string_t end_date=U(""),
                               utility::string_t lang=U(""));
        // Backward-compatible no-param overload (deprecated — use the full-param version)
        [[deprecated("use get_financial_daily(symbols, market, fields) instead")]]
        value get_financial_daily() { return get_financial_daily(value::array(), U("US"), value::array()); }
        value get_financial_report(const value &symbols, utility::string_t market, const value &fields,
                                   utility::string_t period_type=U("Quarterly"), time_t begin_date=-1,
                                   time_t end_date=-1, utility::string_t lang=U(""));
        value get_financial_report(const value &symbols, const value &fields,
                                   utility::string_t period_type=U("Quarterly"), time_t begin_date=-1,
                                   time_t end_date=-1, utility::string_t lang=U(""));
        // begin_date/end_date are epoch-ms int64 (matches Java's Date → fastjson epoch-ms
        // wire shape, Rust's Option<i64>, and get_financial_report above). Server rejects
        // string dates with 'biz param error(failed to parse parameters in biz_content)'.
        // Pass -1 or 0 to omit. Use Utils::date_string_to_timestamp("YYYY-MM-DD") to
        // convert human dates.
        value get_corporate_action(const value &symbols, const utility::string_t &market=U(""),
                                   const utility::string_t &action_type=U(""), time_t begin_date=-1,
                                   time_t end_date=-1);
        value get_corporate_symbol_change(const value &symbols, const utility::string_t &market=U(""),
                                          time_t begin_date=-1, time_t end_date=-1);
        value get_corporate_delisting(const value &symbols, const utility::string_t &market=U(""),
                                      time_t begin_date=-1, time_t end_date=-1);
        value get_corporate_ipo(const value &symbols, const utility::string_t &market=U(""),
                                time_t begin_date=-1, time_t end_date=-1);
        value get_corporate_split(const value &symbols, const utility::string_t &market=U(""),
                                  time_t begin_date=-1, time_t end_date=-1);
        value get_corporate_dividend(const value &symbols, const utility::string_t &market=U(""),
                                     time_t begin_date=-1, time_t end_date=-1);
        value get_financial_currency(const value &symbols, utility::string_t market=U(""), utility::string_t lang=U(""));
        value get_financial_exchange_rate(const value &currency_list, utility::string_t begin_date=U(""), utility::string_t end_date=U(""),
                                         utility::string_t timezone=U(""), utility::string_t lang=U(""));

        value get_industry_list(utility::string_t industry_level=U("GGROUP"), utility::string_t lang=U(""));
        value get_industry_stocks(utility::string_t industry_id, utility::string_t market=U("US"), utility::string_t lang=U(""));
        value get_stock_industry(utility::string_t symbol, utility::string_t market=U("US"), utility::string_t sec_type=U(""), utility::string_t lang=U(""));

        /** Other quote related api **/
        value get_stock_fundamental(const value &symbols, utility::string_t market=U(""), utility::string_t sec_type=U(""), utility::string_t lang=U(""));
        value get_trade_rank(utility::string_t market=U(""), utility::string_t lang=U(""));
        value get_quote_overnight(const value &symbols, utility::string_t lang=U(""));
        value get_broker_hold(utility::string_t market=U("HK"), utility::string_t order_by=U(""), utility::string_t direction=U(""),
                              int limit=0, int page=0, utility::string_t lang=U(""));
        value get_market_scanner_tags(utility::string_t market=U(""), const value &multi_tags_fields=value::null());

        // Market scanner. market defaults to "US"; pass e.g. "HK" or "AU" for other markets.
        value get_market_scanner(utility::string_t market=U("US"));

        // general
        value get_kline_quota(bool with_details = false);
        value get_addon_entitlements();

    };
}
#endif //TIGERAPI_QUOTE_CLIENT_H
