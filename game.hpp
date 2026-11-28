#pragma once
#include "gamestate.hpp"
#include "cli.hpp"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <ctime>
#include <cmath>

class Game
{
public:
    Game( const char* saveFile )
        : m_state( saveFile )
        , m_landPrice( 0 )
        , m_order( { 0, 0 } )
    {
        std::srand( std::time( 0 ) );
    }

    int play()
    {
        std::cout << std::endl;
        if ( m_state.hasSave() )
        {
            if ( requestBool( "Обнаружен файл с сохранением. Загрузить?" ) )
                if ( m_state.load() )
                    error( "Не удалось загрузить сохранение." );
            std::cout << std::endl;
        }

        bool isShowBrief = true;
        bool isGameOver = false;
        while ( m_state.year() <= 10 )
        {
            std::cout << "Мой повелитель, соизволь поведать тебе: " << std::endl;
            if ( isShowBrief )
            {
                playBrief();
                isShowBrief = false;
            }
            else
            {
                playEvents();
                if ( m_state.resources().people <= 0 )
                {
                    std::cout << "Сожалеем, весь ваш народ умер." << std::endl;
                    std::cout << std::endl;
                    isGameOver = true;
                    break;
                }
                if ( m_state.resources().diedPrec > 45 )
                {
                    std::cout << "Из-за голода, народ устроил бунт, и изгнал вас их города. "
                                 "Теперь вы вынуждены влачить жалкое существование в изгнании." << std::endl;
                    std::cout << std::endl;
                    isGameOver = true;
                    break;
                }
                if ( m_state.year() >= 10 )
                {
                    break;
                }
                if ( requestBool( "Сохранить текущий прогресс?" ) )
                {
                    if ( m_state.save() )
                        error( "Не удалось сохранить прогресс." );
                }
                std::cout << std::endl;
            }

            m_state.toNextYear();

            std::cout << "Что пожелаешь, повелитель?" << std::endl;
            playOrder();
        }

        if ( !isGameOver && m_state.year() >= 10 )
            summary();

        return 0;
    }

private:
    void playBrief()
    {
        if ( m_state.isJustBegan() )
            std::cout << "\tМы рады, что вы взошли на престол;" << std::endl;
        else
            std::cout << "\tВ " << m_state.year() << " году вашего высочайшего правления" << std::endl;
        std::cout << "\tНаселение города сейчас составляет " << m_state.resources().people << " человек;" << std::endl;
        std::cout << "\tНа данный момент " << m_state.resources().food << " бушеля в амбарах;" << std::endl;
        std::cout << "\tГород сейчас занимает " << m_state.resources().land << " акров;" << std::endl;
        std::cout << "\tСтоимость земли - " << ( m_landPrice = landPrice() ) << " бушелей за акр." << std::endl;
        std::cout << std::endl;
    }

    void playEvents()
    {   
        m_landPrice = landPrice();
        const auto fpa = yield();
        const auto lived = m_state.resources().people;
        const auto harvested = harvest( fpa );
        const auto eaten = rats();
        const auto died = hunger();
        m_state.resources().diedPrec = lived > 0 ? died * 100 / lived : 0;
        const auto arrived = arrive( died, fpa );
        const auto plagued = plague();

        std::cout << "\tВ " << m_state.year() << " году вашего высочайшего правления" << std::endl;
        if ( died )
            std::cout << "\tС голоду умерли " << died << " человек;" << std::endl;
        if ( arrived )
            std::cout << "\tВ наш великий город прибыли " << arrived << " человек;" << std::endl;
        if ( plagued )
            std::cout << "\tЧума уничтожила половину населения;" << std::endl;
        std::cout << "\tНаселение города сейчас составляет " << m_state.resources().people << " человек;" << std::endl;
        std::cout << "\tМы собрали " << harvested << " бушелей пшеницы, по " << fpa << " бушеля с акра;" << std::endl;
        std::cout << "\tКрысы истребили " << eaten << " бушелей пшеницы, оставив " << m_state.resources().food << " бушеля в амбарах;" << std::endl;
        std::cout << "\tГород сейчас занимает " << m_state.resources().land << " акров;" << std::endl;
        std::cout << "\tСтоимость земли - " << m_landPrice << " бушелей за акр." << std::endl;
        std::cout << std::endl;
    }

    void playOrder()
    {
        const auto landBought = requestInteger( "\tСколько акров земли повелеваешь купить?", 0, std::floor( m_state.resources().food / m_landPrice ) );
        m_state.resources().food -= landBought * m_landPrice;
        m_state.resources().land += landBought;
        const auto landSold = requestInteger( "\tСколько акров земли повелеваешь продать?", 0, m_state.resources().land );
        m_state.resources().food += landSold * m_landPrice ;
        m_state.resources().land -= landSold;
        m_order.foodAte = requestInteger( "\tСколько бушелей пшеницы повелеваешь съесть?", 0, m_state.resources().food );
        m_state.resources().food -= m_order.foodAte;
        m_order.landSwon = requestInteger( "\tСколько акров земли повелеваешь засеять?", 0, std::min( m_state.resources().land, std::min( ( m_state.resources().food ) * 2, m_state.resources().people * 10 ) ) );
        m_state.resources().food -= m_order.landSwon / 2;
        std::cout << std::endl;
    }

    decltype( Resources::people ) hunger()
    {
        const auto mayLive = m_order.foodAte / 20L;
        const auto died = std::max( 0L, m_state.resources().people - mayLive );
        m_state.resources().people -= died;
        return died;
    }

    decltype( Resources::people ) arrive( decltype( Resources::people ) died, decltype( Resources::food ) yield )
    {
        auto arrived = died / 2L + ( 5L - yield ) * m_state.resources().food / 600L + 1L;
        arrived = std::max( arrived, 0L );
        arrived = std::min( arrived, 50L );
        m_state.resources().people += arrived;
        return arrived;
    }

    bool plague()
    {
        const auto probability = std::rand() / static_cast<double>( RAND_MAX );
        if ( probability < 0.15 )
        {
            m_state.resources().people /= 2;
            return true;
        }
        return false;
    }

    decltype( Resources::food ) yield()
    {
        return std::ceil( ( std::max( std::rand(), 1 ) / static_cast<double>( RAND_MAX ) ) * 6 );
    }

    decltype( Resources::food ) harvest( decltype( Resources::food ) yield )
    {
        const auto food = m_order.landSwon * yield;
        m_state.resources().food += food;
        return food;
    }

    decltype( Resources::food ) rats()
    {
        const auto eaten = m_state.resources().food * ( std::rand() / static_cast<double>( RAND_MAX ) ) * 0.07;
        m_state.resources().food -= eaten;
        return eaten;
    }

    decltype( Resources::food ) landPrice()
    {
        return std::ceil( ( std::max( std::rand(), 1 ) / static_cast<double>( RAND_MAX ) ) * 10 + 16 );
    }

    void summary()
    {
        decltype( Resources::diedPrec ) p = 0;
        for ( decltype( m_state.year() ) i = 0; i <= m_state.year() - 1; ++i )
            p += m_state.history().at( i ).diedPrec;
        p /= m_state.year();
        const auto l = m_state.resources().people > 0 ? m_state.resources().land / m_state.resources().people : 1.0;
        if ( p > 33 || l < 7 )
            std::cout << "Из-за вашей некомпетентности в управлении, "
                         "народ устроил бунт, и изгнал вас их города. "
                         "Теперь вы вынуждены влачить жалкое существование в изгнании." << std::endl;
        else if ( p > 10 || l < 9 )
            std::cout << "Вы правили железной рукой, подобно Нерону и Ивану Грозному. "
                         "Народ вздохнул с облегчением, "
                         "и никто больше не желает видеть вас правителем." << std::endl;
        else if ( p > 3 || l < 10 )
            std::cout << "Вы справились вполне неплохо, у вас, конечно, "
                         "есть недоброжелатели, но многие хотели бы увидеть "
                         "вас во главе города снова" << std::endl;
        else
            std::cout << "Фантастика! Карл Великий, Дизраэли и Джефферсон вместе не справились бы лучше" << std::endl;
        std::cout << std::endl;
    }

private:
    GameState m_state;
    decltype( Resources::food ) m_landPrice;
    struct {
        decltype( Resources::food ) foodAte;
        decltype( Resources::land ) landSwon;
    } m_order;
};